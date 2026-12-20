"""Bounded, read-only validation of the observed Gen2 subset. Never writes a package."""
import argparse
from collections import Counter
from contextlib import redirect_stdout
from hashlib import sha256
from io import BytesIO, StringIO
import json
from pathlib import Path
from struct import unpack_from
import sys
from zipfile import ZipFile

sys.path.insert(0, str(Path(__file__).resolve().parent))
import check_pairs
import gen2_assets as assets
import gen2_audit as audit
from gen2_assets import check

NOTHING = "23d334eca378f97348413e93ff74424287b77e6c878b14c957326a150b0dbc9b"
FPRJ = "6b67d11894d2c34b2b628f809b27087a8f6db9d36e759ffe005e1ee120db72b3"
KNOWN = {assets.TECH: "Tech HUD VI", assets.SKIES: "Two Skies Pop", NOTHING: "NothingRus V2"}
LIMIT = 450000
SOURCES = set("0811 0911 0a11 1011 1111 1211 1811 2012 1812 1012 0841 0821 0822 0823 2031 3031".split())


def source_pair(data, digest, path):
    # XML and ZIP parsing only for exact W0.3 pairs. Keep stdout JSON clean.
    with redirect_stdout(StringIO()):
        if digest == assets.TECH:
            archive = assets.pinned(path, assets.SOURCE, 743209)
            with ZipFile(BytesIO(archive)) as z:
                check_pairs.compare(z.read(assets.BASE+"tech_hud_vi.fprj"), data,
                                    lambda name: z.read(assets.BASE+"images/"+name))
        else:
            check(digest == NOTHING, "no pinned source pair")
            check_pairs.compare(assets.pinned(path, FPRJ, 13940), data)


def frames(record, array):
    # NothingRus FPRJ has 61 entries for widget_DistKm. Keep W0.5 unchanged.
    if not array or len(record) < 12 or record[1] <= 43:
        yield from assets.frames(record, array)
        return
    n = record[1]
    check(n <= 61 and record[:4] == bytes((40, n, 12, 0)), "array header or count")
    w, h, total = unpack_from("<HHI", record, 4)
    assets.dimensions(w, h)
    pos = 12+4*n
    check(pos+total == len(record), "array size")
    sizes = unpack_from(f"<{n}I", record, 12)
    check(sum(sizes) == total, "array lengths")
    for size in sizes:
        check(32 <= size <= 65536 and size % 4 == 0, "array frame size")
        yield w, h, record[pos:pos+size]
        pos += size


def trace_eob(frame, w, h):
    """Measure the single-strip literal 256 relative to its stored control bit."""
    n, extra = unpack_from(">HH", frame, 20)
    p = 24+4*(n+extra)
    check(unpack_from(">HH", frame, p) == (h, 1), "unexpected EOB layout")
    start = 8+unpack_from(">I", frame, p+4)[0]
    end = 8+unpack_from(">I", frame, 8)[0]
    header = audit.Reader(frame[p+8:start])
    lit, dist = audit.trees(header)
    bits = audit.Reader(frame[start:end]+bytes(1))
    check(bits.take(3) == 5, "control")
    eob = {}

    def traced(reader):
        before = reader.pos
        s = lit(reader)
        if s == 256:
            eob.update(offset=before, width=reader.pos-before)
        return s

    audit.block(bits, traced, dist, (w+1)*h)
    stored = (end-start)*8
    check(eob["offset"] < stored < bits.pos <= stored+2, "not a partial EOB")
    return dict(eob, strip_byte=start, stored_bits=stored, padding=stored-bits.pos,
                tree_bits=header.pos, rounding=(-header.pos) % 8)


def image(frame, w, h, pinned):
    count, tree, rgba = assets.decode(w, h, frame)
    result = dict(strips=count, tree_bits=tree, status="PASS")
    if rgba is None:
        # No channel interpretation. Check the actual strip boundaries independently.
        end = 8+unpack_from(">I", frame, 8)[0]
        rows, = unpack_from(">H", frame, 24)
        offsets = [8+x for x in unpack_from(f">{count}I", frame, 28)] + [end]
        header = audit.Reader(frame[28+4*count:offsets[0]])
        lit, dist = audit.trees(header)
        check(header.pos == tree and header.finish() < 32, "preview tree")
        pads = []
        for i, (a, b) in enumerate(zip(offsets, offsets[1:])):
            bits = audit.Reader(frame[a:b])
            check(bits.take(3) == 4+(b == end), "preview control")
            audit.block(bits, lit, dist, (3*w+1)*min(rows, h-i*rows))
            pads.append(bits.finish())
            check(pads[-1] < (8 if count == 2 and b == end else 32), "preview padding")
        result.update(padding=pads, status="WARNING", reason="three-byte channel order unknown")
        return result
    try:
        info, other = audit.audit(frame)
    except ValueError as exc:
        if str(exc) != "short bitstream" or not pinned:
            raise
        info, other = audit.audit(frame, probe_tail=True)
        trace = trace_eob(frame, w, h)
        check(info[3] == (trace["padding"],), "EOB mismatch")
        result.update(status="WARNING", reason="partial EOB", eob=trace)
    check(other == rgba and info[:3] == (w, h, tree) and len(info[3]) == count, "audit mismatch")
    n, extra = unpack_from(">HH", frame, 20)
    alpha = frame[27:24+4*(n+extra):4]
    result.update(colors=n+extra, alpha=[min(alpha), max(alpha)], padding=info[3])
    return result


def widgets(records, warnings):
    used = set()
    rows = []
    for key, placement in records.items():
        if key >> 24:
            continue
        check(len(placement) == 16, "placement size")
        if placement == bytes(16):
            warnings.append(f"placement {key} all zero, excluded")
            used.add(key)
            continue
        ref, x, y = unpack_from("<IHH", placement)
        check(ref in records and ref >> 24 in (2, 7), f"widget {key} target")
        used.update((key, ref))
        resource = ref
        digits, spacing, right = 1, 0, False
        row = dict(id=key, target=f"{ref:08x}", anchor=[x, y])
        if ref >> 24 == 7:
            binding = records[ref]
            check(len(binding) >= 16, "binding size")
            resource, = unpack_from("<I", binding, 8)
            check(resource in records and resource >> 24 == 3, f"widget {key} array")
            used.add(resource)
            source = binding[:2].hex()
            row.update(source=source, array=f"{resource:08x}")
            if source not in SOURCES:
                warnings.append(f"widget {key} unverified source {source}")
            digits, style = binding[2:4]
            if digits:
                check(len(binding) == 20 and records[resource][1] >= 10, "digit binding")
                check(style in (0x10, 0x11, 0x14, 0x15), "unsupported digit style")
                right = style in (0x10, 0x14)
                spacing = binding[13]
                row.update(digits=digits, spacing_byte=spacing)
                if spacing >= 128:
                    warnings.append(f"widget {key} spacing unknown, first cell only")
                    digits, spacing = 1, 0
            else:
                check(style == 0x20 and len(binding) == 16+4*records[resource][1],
                      "indexed binding length")
                digits = 1
        w, h = unpack_from("<HH", records[resource], 4)
        width = w*digits + (digits-1)*spacing
        left = x-width if right else x
        check(0 <= left and left+width <= 320 and y+h <= 385, f"widget {key} bounds")
        row["checked_rect"] = [left, y, width, h]
        rows.append(row)
    check(rows, "missing active placement")
    for orphan in sorted(records.keys()-used):
        check(orphan >> 24 in (2, 3), "unreferenced binding")
        warnings.append(f"image {orphan:08x} no known placement")
    return rows


def inspect(data, report, source=None):
    records, tail = assets.directory(data)
    report["checks"]["directory"] = "PASS"
    digest = sha256(data).hexdigest()
    groups = Counter(k >> 24 for k in records)
    check(groups.keys() <= {0, 2, 3, 7}, "unsupported resource group")
    warnings = report["warnings"]
    warnings.append("unverified header fields, directory metadata and firmware semantics")
    report.update(sha256=digest, sample=KNOWN.get(digest, "unverified"), groups=dict(groups),
                  resources=len(records), source_checked=False)
    if source is not None:
        source_pair(data, digest, source)
        report["source_checked"] = True
    images = report["frames"]
    pixels = 0
    for key, record in [*records.items(), (None, tail)]:
        if key is not None and key >> 24 not in (2, 3):
            continue
        name = "preview" if key is None else f"{key:08x}"
        for index, (w, h, frame) in enumerate(frames(record, key is not None and key >> 24 == 3)):
            pixels += w*h
            check(len(images) < 1500 and pixels <= 6500000, "aggregate image budget")
            try:
                result = image(frame, w, h, digest in KNOWN)
            except ValueError as exc:
                raise ValueError(f"{name}[{index}] {exc}") from exc
            images.append(dict(resource=name, index=index, width=w, height=h, **result))
    report["checks"]["descriptors"] = "PASS"
    report["widgets"] = widgets(records, warnings)
    report["checks"]["placements"] = "WARNING" if len(warnings) > 1 else "PASS"
    report["bindings"] = sum("source" in row for row in report["widgets"])
    # Complete packages retain unknown metadata even when every scoped check passes.
    report["status"] = "WARNING"


def validate(data, source=None):
    report = dict(status="FAIL", checks={}, warnings=[], frames=[], widgets=[], size=len(data))
    try:
        inspect(data, report, source)
    except (ValueError, OSError) as exc:
        report["error"] = str(exc)
    report["frame_counts"] = dict(Counter(i["status"] for i in report["frames"]))
    return report


def summary(report):
    print(report["status"], report.get("sample", ""), report["size"], "bytes",
          report.get("resources", 0), "records,", len(report["widgets"]), "widgets,",
          report.get("bindings", 0), "bindings,",
          "frames", report["frame_counts"])
    print("checks", report.get("checks", {}))
    if "error" in report:
        print("FAIL", report["error"])
    for warning in report["warnings"]:
        print("WARNING", warning)
    for row in report["frames"]:
        if row["status"] != "PASS":
            print("WARNING", row["resource"], row["index"], row["reason"], row.get("eob", ""))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("file", type=Path)
    parser.add_argument("--source", type=Path, help="pinned Tech ZIP or NothingRus FPRJ")
    parser.add_argument("--json", action="store_true")
    args = parser.parse_args()
    try:
        check(args.file.is_file(), "expected regular file")
        size = args.file.stat().st_size
        check(size <= LIMIT, "package size limit")
        with args.file.open("rb") as f:
            report = validate(f.read(LIMIT+1), args.source)
    except (ValueError, OSError) as exc:
        report = dict(status="FAIL", error=str(exc), size=0, frames=[], widgets=[],
                      warnings=[], frame_counts={})
    if args.json:
        print(json.dumps(report, ensure_ascii=True))
    else:
        summary(report)
    return int(report["status"] == "FAIL")


if __name__ == "__main__":
    sys.exit(main())
