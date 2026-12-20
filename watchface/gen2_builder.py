"""WristNav V0.0.3 offline layout. No container serializer or device transport."""
import argparse
from hashlib import sha256
import json
from pathlib import Path
from struct import pack, unpack_from
import sys
from tempfile import mkdtemp

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gen2_validator as validator
from gen2_assets import BUILD, check, decode, directory, pinned
from gen2_encoder import encode

VERSION = "0.0.3"
ORDER = (0, 7, 2, 3)
UNKNOWN = ("header_identity", "header_flags", "directory_word", "placement_tail",
           "binding_defaults", "weekday_epoch", "preview_policy", "integrity_rules")
DAYS = ("T2", "T3", "T4", "T5", "T6", "T7", "CN")
DIGITS = tuple("0123456789")
SPECS = {
    "background": (320, 385, ("route",)),
    "large": (44, 72, DIGITS),
    "small": (16, 28, DIGITS),
    "week": (40, 28, DAYS),
    "preview": (320, 385, ("demo",)),
}
# name, array, raw source pair, digit count (0 means indexed), x, y, demo text
FIELDS = (
    ("hour", "large", "0811", 2, 60, 76, "18"),
    ("minute", "large", "1011", 2, 172, 76, "25"),
    ("weekday", "week", "2012", 0, 32, 22, "T2"),
    ("day", "small", "1812", 2, 92, 22, "07"),
    ("month", "small", "1012", 2, 136, 22, "09"),
    ("battery", "small", "0841", 3, 216, 22, "085"),
)
MINT = bytes.fromhex("5dfcd4ff")
INK = bytes.fromhex("081522ff")
GRID = bytes.fromhex("183744ff")
WHITE = bytes.fromhex("f4ffffff")


def glyph(label, w, h):
    """Original seven-segment digits and compact weekday labels."""
    patterns = ("abcdef", "bc", "abdeg", "abcdg", "bcfg", "acdfg",
                "acdefg", "abc", "abcdefg", "abcdfg")
    pixels = bytearray(w*h*4)
    cell = w//len(label)
    t = max(2, cell//7)
    for index, char in enumerate(label):
        for y in range(1, h-1):
            for x in range(1, cell-1):
                left, right = x <= t, x >= cell-1-t
                top, bottom = y <= t, y >= h-1-t
                upper = y < h//2
                if char.isdigit():
                    segments = (top, right and upper, right and not upper, bottom,
                                left and not upper, left and upper, abs(y-h//2)*2 < t+1)
                    on = any(segments[ord(c)-97] for c in patterns[int(char)])
                elif char == "T":
                    on = top or abs(x-cell//2) <= t//2
                elif char == "C":
                    on = top or bottom or left
                else:
                    on = left or right or abs(x*h-y*cell) <= h
                if on:
                    p = 4*(y*w+index*cell+x)
                    pixels[p:p+4] = WHITE if w == 44 else MINT
    return bytes(pixels)


def background():
    def color(x, y):
        if abs(x-160) <= 4 and min(abs(y-96), abs(y-128)) <= 4:
            return MINT
        if abs(x-130) <= 1 and 24 <= y < 48:
            return GRID
        if (x-271)**2+(y-30)**2 <= 9 or (x-283)**2+(y-42)**2 <= 9:
            return MINT
        if 25 <= y <= 47 and abs(x+y-313) <= 1:
            return MINT
        if y >= 180:
            if (abs(x-100) <= 4 and y >= 264 or abs(y-264) <= 4 and 100 <= x <= 222
                    or abs(x-222) <= 4 and 218 <= y <= 264
                    or 198 <= y <= 222 and abs(x-222)*2 <= y-198):
                return MINT
            if x % 48 < 2 or y % 48 < 2:
                return GRID
        return INK
    return b"".join(color(x, y) for y in range(385) for x in range(320))


def originals():
    # One fixed design reference, independent of the planned offsets.
    images = {"background": [background()]}
    for name in ("large", "small", "week"):
        w, h, labels = SPECS[name]
        images[name] = [glyph(label, w, h) for label in labels]
    preview = bytearray(images["background"][0])
    for _, name, _, digits, x, y, text in FIELDS:
        w, h, labels = SPECS[name]
        for i, label in enumerate(text if digits else [text]):
            rgba = images[name][labels.index(label)]
            for p in range(w*h):
                if rgba[4*p+3]:
                    dst = 4*((y+p//w)*320+x+i*w+p%w)
                    preview[dst:dst+4] = rgba[4*p:4*p+4]
    images["preview"] = [bytes(preview)]
    return images


def layout(sizes):
    """Return logical directory slots and physical spans without a header buffer."""
    groups = []
    slot = 256
    entries = {}
    for group in range(10):
        ids = sorted(key for key in sizes if key >> 24 == group)
        groups.append(dict(group=group, count=len(ids), start=slot))
        for i, key in enumerate(ids):
            check(key == (group << 24)+i and i < 64, "non-contiguous ID")
            entries[key] = slot
            slot += 16
    spans = {}
    for group in ORDER:
        for key in entries:
            if key >> 24 == group:
                n = sizes[key]
                check(n > 0 and n % 4 == 0, "unaligned record")
                spans[key] = dict(id=key, slot=entries[key], offset=slot, size=n)
                slot += n
    check(len(spans) == len(sizes), "unsupported group")
    return groups, spans, slot


def references():
    """Optional read-only cross-check against the W0.7 pinned files."""
    for name, digest, size, source, expected_eob in (
        ("w05/tech-hud-vi.bin", validator.assets.TECH, 80460, BUILD/'w05/tech.zip', 5),
        ("w05/two-skies-pop.bin", validator.assets.SKIES, 449052, None, 14),
        ("w07/n.bin", validator.NOTHING, 101004, BUILD/'w07/n.fprj', 8),
    ):
        data = pinned(BUILD/name, digest, size)
        records, tail = directory(data)
        groups, spans, end = layout({k: len(v) for k, v in records.items()})
        for g in groups:
            check(unpack_from("<II", data, 176+8*g["group"]) == (g["count"], g["start"]),
                  "group mismatch")
        for key, row in spans.items():
            check(unpack_from("<I", data, row["slot"]+4)[0] == 0, "changed opaque word")
            check(unpack_from("<I4xII", data, row["slot"]) ==
                  (key, row["offset"], row["size"]), "span mismatch")
        check(end == len(data)-len(tail), "preview start")
        report = validator.validate(data, source)
        check(sum("eob" in f for f in report["frames"]) == expected_eob, "EOB count")
        check(report["status"] == "WARNING", "reference validation")
        print(name, len(spans), end, len(tail), "mirror", unpack_from("<I", data, 172)[0],
              "EOB warnings", sum("eob" in f for f in report["frames"]))


def filename(name, index):
    return f"{name}-{index:02}.frame"


def plan(files):
    sizes = {0: 16}
    widgets = [dict(name="background", id=0, target=2 << 24, x=0, y=0)]
    arrays = {"large": 3 << 24, "small": (3 << 24)+1, "week": (3 << 24)+2}
    for i, (name, array, source, digits, x, y, demo) in enumerate(FIELDS):
        target = (7 << 24)+i
        sizes[i+1] = 16
        sizes[target] = 20 if digits else 16+4*len(DAYS)
        widgets.append(dict(name=name, id=i+1, target=target, x=x, y=y, source=source,
                            array=arrays[array], digits=digits, spacing=0 if digits else None,
                            style=0x15 if digits else 0x20, demo=demo))
    images = {}
    for name, (w, h, labels) in SPECS.items():
        key = arrays.get(name, 2 << 24 if name == "background" else None)
        pos = 12 + (4*len(labels) if name in arrays else 0)
        frames = []
        for i, label in enumerate(labels):
            fn = filename(name, i)
            data = files[fn]
            frames.append(dict(file=fn, label=label, relative=pos, size=len(data),
                               sha256=sha256(data).hexdigest()))
            pos += len(data)
        if key is not None:
            sizes[key] = pos
        images[name] = dict(id=key, width=w, height=h, size=pos, frames=frames)
    groups, spans, end = layout(sizes)
    for image in images.values():
        image["offset"] = end if image["id"] is None else spans[image["id"]]["offset"]
    return dict(version=VERSION, profile=3651, screen=[320, 385], offline_only=True,
                metadata={key: dict(status="UNKNOWN", value=None) for key in UNKNOWN},
                groups=groups, records=list(spans.values()), widgets=widgets, images=images,
                preview_start=end, planned_size=end+images["preview"]["size"])


def refuse_export(model):
    if any(model.get("metadata", {}).get(k, {}).get("status") != "VERIFIED" for k in UNKNOWN):
        raise ValueError("export blocked by UNKNOWN metadata")
    raise ValueError("package export unsupported in W0.8")


def check_widgets(model):
    # Isolated validator inputs only. Vary opaque bytes to prove checks do not
    # depend on guessed values. No header, directory or image payload is attached.
    for marker in (0x55, 0xaa):
        sections = {}
        for im in model["images"].values():
            if im["id"] is not None:
                sections[im["id"]] = pack("<BB2xHH", 40, len(im["frames"]), im["width"], im["height"])
        for row in model["widgets"]:
            sections[row["id"]] = pack("<IHH", row["target"], row["x"], row["y"])+bytes([marker])*8
            if "array" in row:
                size = 20 if row["digits"] else 44
                block = bytearray([marker])*size
                block[:4] = bytes.fromhex(row["source"])+bytes([row["digits"], row["style"]])
                block[8:12] = pack("<I", row["array"])
                if row["digits"]:
                    block[13] = row["spacing"]
                sections[row["target"]] = block
        warnings = []
        checked = validator.widgets(sections, warnings)
        check(len(checked) == 7 and not warnings, "widget validation")


def validate(model, files):
    """Validate this specific design, including its exact assets and offsets."""
    check(set(model.get("metadata", {})) == set(UNKNOWN), "missing metadata")
    names = {filename(name, i) for name, (_, _, labels) in SPECS.items()
             for i in range(len(labels))}
    check(set(files) == names, "missing or extra asset")
    ids = [record["id"] for record in model["records"]]
    check(len(ids) == len(set(ids)), "duplicate ID")
    cursor = 256+16*len(ids)
    for record in model["records"]:
        check(record["offset"] == cursor and cursor % 4 == 0, "gap or overlap")
        cursor += record["size"]
    check(cursor == model["preview_start"] and model["planned_size"] <= validator.LIMIT,
          "preview boundary or budget")
    check(model == plan(files), "model differs from V0.0.3 design")
    check_widgets(model)
    expected = originals()
    pixels = count = 0
    for name, im in model["images"].items():
        w, h = im["width"], im["height"]
        array = len(im["frames"]) > 1
        lengths = [row["size"] for row in im["frames"]]
        prefix = bytes((40, len(lengths), 12, 0)) if array else bytes((40, 12, 0, 0))
        descriptor = prefix+pack("<HHI", w, h, sum(lengths))
        if array:
            descriptor += pack(f"<{len(lengths)}I", *lengths)
        isolated = descriptor+b"".join(files[row["file"]] for row in im["frames"])
        check(len(isolated) == im["size"], "descriptor size")
        for i, (fw, fh, frame) in enumerate(validator.frames(isolated, array)):
            check(validator.image(frame, fw, fh, pinned=False)["status"] == "PASS",
                  "strict image validation")
            check(decode(w, h, frame)[2] == expected[name][i], "pixel mismatch")
            pixels += w*h
            count += 1
    return count, pixels


def build():
    files = {}
    for name, originals_for_name in originals().items():
        w, h, _ = SPECS[name]
        for i, rgba in enumerate(originals_for_name):
            files[filename(name, i)] = encode(w, h, rgba)
    return plan(files), files


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compare", action="store_true", help="check existing pinned samples")
    parser.add_argument("--save", action="store_true", help="save JSON and separate frames under build/w08")
    args = parser.parse_args()
    if args.compare:
        references()
    model, files = build()
    count, pixels = validate(model, files)
    print("PASS", count, "frames,", pixels, "pixels,", model["planned_size"], "planned bytes")
    print("WARNING unknown metadata, package export unavailable")
    if args.save:
        root = BUILD/"w08"
        root.mkdir(parents=True, exist_ok=True)
        folder = Path(mkdtemp(prefix="model-", dir=root))
        for fn, data in files.items():
            (folder/fn).write_bytes(data)
        path = folder/"wristnav-v0.0.3.json"
        path.write_text(json.dumps(model, indent=2, sort_keys=True)+"\n", encoding="utf8", newline="\n")
        validate(json.loads(path.read_text(encoding="utf8")),
                 {f.name: f.read_bytes() for f in folder.glob("*.frame")})
        print(path.relative_to(BUILD.parent))


if __name__ == "__main__":
    main()
