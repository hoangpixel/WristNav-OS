"""Read-only Gen2 asset study. Input is limited to two pinned community samples."""
import argparse
import json
import os
import tempfile
import zlib
from collections import Counter
from hashlib import sha256
from io import BytesIO
from pathlib import Path
from struct import pack, unpack_from
from xml.etree import ElementTree
from zipfile import ZipFile

TECH = "6499c8028245a4c6f0a5b2f352fabb14f639667a4587af0c587d67e94bfe135b"
SOURCE = "d190d4f7850264ad213dcc5bf0c44b140a70246da363c3fdb5e7d803a40d2f84"
SKIES = "6a461ee1df39a0c23fa290a3b6678caf367d4a0a5eb3122d3dd1fe2b2a7c18f1"
BASE = "redmi-watch-5-active-tech-hud-vi/src/watchface/"
BUILD = Path(__file__).resolve().parents[1] / "build"
PNG = b"\x89PNG\r\n\x1a\n"


def check(ok, message):
    if not ok:
        raise ValueError(message)


def pinned(path, digest, size):
    with path.open("rb") as stream:
        data = stream.read(size + 1)
    check(len(data) == size and sha256(data).hexdigest() == digest, "unexpected input")
    return data


def directory(data):
    check(256 <= len(data) <= 450000 and data[:8] == bytes.fromhex("5aa5341200000100"),
          "container header")
    end, = unpack_from("<I", data, 32)
    check(256 <= end <= len(data) - 12, "tail boundary")
    cursor = 256
    spans = []
    for group in range(10):
        count, start = unpack_from("<II", data, 176 + 8*group)
        check(start == cursor and count <= 64 and cursor + 16*count <= end, "table range")
        for index in range(count):
            key, _, offset, size = unpack_from("<4I", data, cursor)
            check(key == (group << 24) + index, "resource ID")
            check(0 < size <= end - offset, "resource range")
            spans.append((offset, offset + size, key))
            cursor += 16
    records = {}
    for start, stop, key in sorted(spans):
        check(start == cursor, "overlap or gap")
        records[key] = data[start:stop]
        cursor = stop
    check(cursor == end, "resource end")
    return records, data[end:]


def dimensions(w, h):
    check(0 < w <= 320 and 0 < h <= 385, "dimensions")


def frames(record, array):
    check(len(record) >= 12, "descriptor")
    w, h, size = unpack_from("<HHI", record, 4)
    dimensions(w, h)
    count = record[1] if array else 1
    check(1 <= count <= 43, "frame count")
    signature = bytes((40, count, 12, 0)) if array else bytes((40, 12, 0, 0))
    check(record[:4] == signature, "descriptor type")
    pos = 12 + (4*count if array else 0)
    check(pos + size == len(record), "descriptor length")
    sizes = unpack_from(f"<{count}I", record, 12) if array else (size,)
    check(sum(sizes) == size, "frame lengths")
    for length in sizes:
        check(32 <= length <= 65536 and length % 4 == 0, "frame size")
        yield w, h, record[pos:pos+length]
        pos += length


def tree_bits(header):
    """Read the RFC 1951 dynamic tree without the three block control bits."""
    check(0 < len(header) <= 512 and len(header) % 4 == 0, "tree size")
    value = int.from_bytes(header, "little")
    pos = 0

    def take(n):
        nonlocal pos
        check(pos + n <= len(header)*8, "short Huffman header")
        bits = (value >> pos) & ((1 << n) - 1)
        pos += n
        return bits

    literals, distances, count = 257 + take(5), 1 + take(5), 4 + take(4)
    check(literals <= 286 and distances <= 30, "invalid alphabet")
    lengths = [0] * 19
    for symbol in (16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15)[:count]:
        lengths[symbol] = take(3)
    codes = {}
    code = 0
    for width in range(1, 8):
        code *= 2
        for symbol, length in enumerate(lengths):
            if length == width:
                codes[width, code] = symbol
                code += 1
        check(code <= 1 << width, "oversubscribed tree")
    decoded = []
    while len(decoded) < literals + distances:
        code = 0
        for width in range(1, 8):
            code = 2*code + take(1)
            if (width, code) in codes:
                break
        else:
            raise ValueError("invalid code length")
        symbol = codes[width, code]
        if symbol < 16:
            decoded.append(symbol)
        elif symbol == 16:
            check(decoded, "repeat without a predecessor")
            decoded.extend([decoded[-1]] * (3 + take(2)))
        else:
            decoded.extend([0] * ((3 + take(3)) if symbol == 17 else (11 + take(7))))
    check(len(decoded) == literals + distances and decoded[256], "invalid EOB")
    check(value >> pos == 0, "nonzero tree padding")
    return pos


def inflate(data, expected, *, raw=False):
    check(0 < expected <= 385 * (4*320 + 1), "inflate budget")
    stream = zlib.decompressobj(-15 if raw else 15)
    try:
        decoded = stream.decompress(data, expected + 1)
    except zlib.error as exc:
        raise ValueError("invalid DEFLATE") from exc
    check(len(decoded) == expected and stream.eof and not stream.unconsumed_tail,
          "incomplete or oversized stream")
    tail = stream.unused_data
    check(not tail or (raw and len(tail) <= 4 and not any(tail)), "extra stream data")
    return decoded


def strip(chunk, header, bits, last, expected):
    # Each strip keeps the 3 control bits. Restore the shared dynamic tree
    # and mark this isolated in-memory stream final for the raw zlib reader.
    check(chunk and chunk[0] & 7 == (5 if last else 4), "block control")
    payload = int.from_bytes(chunk, "little") >> 3
    block = 5 | (int.from_bytes(header, "little") << 3) | (payload << (bits + 3))
    return inflate(block.to_bytes(len(chunk) + (bits+7)//8, "little"), expected, raw=True)


def decode(w, h, frame):
    dimensions(w, h)
    check(32 <= len(frame) <= 65536, "frame bounds")
    tag = frame[12:16]
    indexed = tag == bytes.fromhex("43082000")
    check(indexed or tag == bytes.fromhex("4c182000"), "image type")
    bpp = 1 if indexed else 3
    check(unpack_from("<II", frame) == (w*h*bpp, 0), "pixel size")
    end = 8 + unpack_from(">I", frame, 8)[0]
    check(0 <= len(frame)-end <= 3 and not any(frame[end:]), "alignment")
    check(unpack_from(">HH", frame, 16) == (w, h), "dimension mismatch")
    colors, extra = unpack_from(">HH", frame, 20)
    # Two single sprites use 00 00 01 00 for 256 entries.
    if (colors, extra) == (0, 256):
        colors, extra = 256, 0
    check(extra == 0 and (1 <= colors <= 256 if indexed else colors == 0), "palette")
    table = 24 + 4*colors
    check(table + 8 <= end, "strip table")
    rows, count = unpack_from(">HH", frame, table)
    check((rows, count) == (h, 1) or (rows == 128 and count == 2 and 128 < h <= 256),
          "unsupported strip geometry")
    start = table + 4 + count*4
    check(start < end, "offset table")
    offsets = [8 + v for v in unpack_from(f">{count}I", frame, table+4)] + [end]
    check(start < offsets[0] <= start + 512 and
          all(a % 4 == 0 and a < b for a, b in zip(offsets, offsets[1:])),
          "strip offsets")
    header = frame[start:offsets[0]]
    bits = tree_bits(header)
    pixels = bytearray()
    stride = w*bpp + 1
    for i in range(count):
        chunk = frame[offsets[i]:offsets[i+1]]
        raw = strip(chunk, header, bits, i == count-1, stride*min(rows, h-i*rows))
        for pos in range(0, len(raw), stride):
            check(raw[pos] == 0, "unexpected row filter")
            pixels.extend(raw[pos+1:pos+stride])
    check(len(pixels) == w*h*bpp, "decoded length")
    if not indexed:
        # No paired source for the three-byte preview. Do not assert RGB order.
        return count, bits, None
    palette = [bytes((r, g, b, a)) for b, g, r, a in
               (frame[j:j+4] for j in range(24, table, 4))]
    check(max(pixels) < colors, "palette index")
    return count, bits, b"".join(palette[v] for v in pixels)


def chunk(tag, data):
    return pack(">I", len(data)) + tag + data + pack(">I", zlib.crc32(tag+data))


def png(w, h, rgba):
    dimensions(w, h)
    check(len(rgba) == w*h*4, "RGBA length")
    header = pack(">IIBBBBB", w, h, 8, 6, 0, 0, 0)
    raw = b"".join(b"\0" + rgba[i:i+w*4] for i in range(0, len(rgba), w*4))
    return (PNG + chunk(b"IHDR", header) + chunk(b"IDAT", zlib.compress(raw))
            + chunk(b"IEND", b""))


def read_png(data, w, h):
    """Reference reader for the pinned non-interlaced RGBA8 source images."""
    dimensions(w, h)
    check(data.startswith(PNG) and len(data) <= 600000, "PNG signature or size")
    pos = 8
    stream = bytearray()
    while True:
        check(pos+12 <= len(data), "PNG chunk header")
        n, tag = unpack_from(">I4s", data, pos)
        end = pos + 8 + n
        check(end+4 <= len(data), "PNG chunk size")
        check(zlib.crc32(data[pos+4:end]) == unpack_from(">I", data, end)[0], "PNG CRC")
        body = data[pos+8:end]
        if pos == 8:
            check(tag == b"IHDR" and body == pack(">IIBBBBB", w, h, 8, 6, 0, 0, 0), "PNG format")
        elif tag == b"IDAT":
            stream.extend(body)
        elif tag == b"IEND":
            check(not body and end+4 == len(data), "PNG end")
            break
        else:
            check(tag[0] & 32, "unexpected critical chunk")
        pos = end+4
    stride = w*4
    raw = inflate(stream, (stride+1)*h)
    out = bytearray()
    prev = bytes(stride)
    for pos in range(0, len(raw), stride+1):
        mode = raw[pos]
        check(mode <= 4, "PNG filter")
        row = bytearray(raw[pos+1:pos+1+stride])
        if mode:
            for i in range(stride):
                left = row[i-4] if i >= 4 else 0
                up = prev[i]
                corner = prev[i-4] if i >= 4 else 0
                estimate = left + up - corner
                a, b, c = abs(estimate-left), abs(estimate-up), abs(estimate-corner)
                paeth = left if a <= b and a <= c else up if b <= c else corner
                predictor = (0, left, up, (left+up)//2, paeth)[mode]
                row[i] = (row[i]+predictor) & 255
        out.extend(row)
        prev = row
    return bytes(out)


def sources(archive, records):
    root = ElementTree.fromstring(archive.read(BASE+"tech_hud_vi.fprj"))
    check(root.get("DeviceType") == "3651", "device")
    screen = root.find("Screen")
    names = {"preview": [screen.attrib["Bitmap"]]}
    for i, widget in enumerate(screen.findall("Widget")):
        key, = unpack_from("<I", records[i])
        if key >> 24 == 2:
            files = [widget.attrib["Bitmap"]]
        else:
            check(key >> 24 == 7, "widget reference")
            key, = unpack_from("<I", records[key], 8)
            check(key >> 24 == 3, "list reference")
            files = [entry.split(":")[-1] for entry in widget.attrib["BitmapList"].split("|")]
        check(names.setdefault(key, files) == files, "inconsistent aliases")
    return names


def compare_pixels(actual, reference):
    check(len(actual) == len(reference) and len(actual) % 4 == 0, "comparison size")
    different = alpha = invisible = 0
    for i in range(0, len(actual), 4):
        if actual[i:i+4] != reference[i:i+4]:
            different += 1
            alpha += actual[i+3] != reference[i+3]
            invisible += actual[i+3] == reference[i+3] == 0
    return dict(pixels=len(actual)//4, exact=len(actual)//4-different,
                different=different, alpha_changed=alpha, both_transparent=invisible)


def write_result(path, data):
    # Replace the directory entry instead of following a stale output link.
    with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as temp:
        temp.write(data)
    os.replace(temp.name, path)


def analyze(data, archive=None, output=None):
    records, tail = directory(data)
    names = sources(archive, records) if archive else {}
    items = {k:v for k, v in records.items() if k >> 24 in (2, 3)}
    items["preview"] = tail
    if archive:
        check(names.keys() == items.keys(), "unmatched resources")
    totals = Counter()
    results = []
    pixels = 0
    for key, descriptor in items.items():
        group = "preview" if key == "preview" else f"{key:08x}"
        parts = list(frames(descriptor, group.startswith("03")))
        if archive:
            check(len(parts) == len(names[key]), "image count")
        for i, (w, h, frame) in enumerate(parts):
            pixels += w*h
            check(pixels <= 6000000, "total pixel budget")
            strips, bits, rgba = decode(w, h, frame)
            info = dict(group=group, index=i, width=w, height=h, strips=strips,
                        tree_bits=bits, tag=frame[12:16].hex(), rgba_decoded=rgba is not None)
            if archive:
                name = names[key][i]
                check(rgba is not None and Path(name).name == name, "source name or type")
                source = read_png(archive.read(BASE+"images/"+name), w, h)
                metrics = compare_pixels(rgba, source)
                totals.update(metrics)
                info.update(metrics, source=name)
                if name == "background.png":
                    design = archive.read(BASE.split("/")[0]+"/assets/backgrounds/background.png")
                    info["vs_design"] = compare_pixels(rgba, read_png(design, w, h))
                if output:
                    path = output / f"{group}-{i:02}.png"
                    write_result(path, png(w, h, rgba))
                    check(read_png(path.read_bytes(), w, h) == rgba, "PNG roundtrip")
            results.append(info)
    if archive:
        check(len(results) == 53 and pixels == 337348, "incomplete Tech HUD")
    return dict(sha256=sha256(data).hexdigest(), frames=len(results), pixels=pixels,
                rgba_frames=sum(r["rgba_decoded"] for r in results),
                two_strips=sum(r["strips"] == 2 for r in results),
                comparison=dict(totals), assets=results)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folder", type=Path, help="local directory with the pinned files")
    parser.add_argument("--skies", action="store_true", help="analyze Two Skies only, no PNG output")
    args = parser.parse_args()
    folder = args.folder
    out = BUILD / "w05" / ("skies" if args.skies else "tech")
    check(not any(p.is_symlink() or p.resolve() != p for p in (BUILD, out.parent, out)),
          "unexpected output location")
    out.mkdir(parents=True, exist_ok=True)
    if args.skies:
        report = analyze(pinned(folder/"two-skies-pop.bin", SKIES, 449052))
    else:
        data = pinned(folder/"tech-hud-vi.bin", TECH, 80460)
        with ZipFile(BytesIO(pinned(folder/"tech.zip", SOURCE, 743209))) as archive:
            report = analyze(data, archive, out)
    path = out/"report.json"
    write_result(path, json.dumps(report, indent=2).encode())
    print(path)
    print({k: v for k, v in report.items() if k != "assets"})
    check(not report["comparison"].get("different"), "source pixel mismatch")


if __name__ == "__main__":
    main()
