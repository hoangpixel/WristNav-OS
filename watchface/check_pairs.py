"""Read-only structural comparisons for two pinned 3651 source/binary pairs."""
import argparse
from hashlib import sha256
from io import BytesIO
from pathlib import Path
from struct import unpack_from
from xml.etree import ElementTree
from zipfile import ZipFile


def check(condition, label):
    if not condition:
        raise ValueError(label)


def pinned(path, digest):
    check(path.stat().st_size <= 800000, path.name)
    data = path.read_bytes()
    check(sha256(data).hexdigest() == digest, path.name)
    return data


def compare(xml, data, images=None):
    root = ElementTree.fromstring(xml)
    check(root.get("DeviceType") == "3651", "profile")
    rows = root.findall("./Screen/Widget")
    check(data[:4].hex() == "5aa53412", "header")
    end, = unpack_from("<I", data, 32)
    check(end <= len(data), "boundary")
    cursor = 256
    records = {}
    spans = []
    for group in range(10):
        count, start = unpack_from("<II", data, 176 + group * 8)
        check(start == cursor and cursor + 16 * count <= end, "directory")
        for i in range(count):
            key, _, offset, size = unpack_from("<4I", data, cursor)
            check(key == (group << 24) + i, "id")
            check(size and offset + size <= end, "span")
            records[key] = data[offset:offset + size]
            spans.append((offset, offset + size))
            cursor += 16
    for start, stop in sorted(spans):
        check(start == cursor, "gap or overlap")
        cursor = stop
    check(cursor == end, "data end")
    seen = set()
    pngs = set()
    bindings = 0
    for i, row in enumerate(rows):
        name = row.get("Name")
        seen.add(i)
        target, x, y = unpack_from("<IHH", records[i])
        left, top, width, height = (int(row.attrib[k]) for k in ("X", "Y", "Width", "Height"))
        check(left + width <= 320 and top + height <= 385, name)
        # Observed anchor convention only for these two samples.
        anchor = left + width if row.get("Alignment") == "2" else left
        check((x, y) == (anchor, top), name + " position")
        seen.add(target)
        block = records[target]
        if row.get("Shape") == "30":
            check(target >> 24 == 2, name)
            files = [row.attrib["Bitmap"]]
            resource = block
        else:
            check(target >> 24 == 7, name)
            source = row.get("Value_Src") or row.attrib["Index_Src"]
            pair = "0a11" if source == "1000911" else source.zfill(4)
            check(block[:2].hex() == pair, name + " source")
            if "Digits" in row.attrib:
                check(block[2] == int(row.attrib["Digits"]), name + " digits")
                check(block[13] == int(row.attrib["Spacing"]), name + " spacing")
                observed = {("0", "0"): 0x15, ("0", "1"): 0x11,
                            ("2", "0"): 0x14, ("2", "1"): 0x10}
                style = row.attrib["Alignment"], row.attrib["Blanking"]
                check(block[3] == observed[style], name + " style")
            key, = unpack_from("<I", block, 8)
            check(key >> 24 == 3, name)
            seen.add(key)
            resource = records[key]
            files = [v.split(":")[-1] for v in row.attrib["BitmapList"].split("|")]
            check(len(files) == resource[1], name + " bitmap count")
            bindings += 1
            print(name, source, pair, x, y, key & 0xffffff, len(files),
                  unpack_from("<HH", resource, 4))
        if images is not None:
            for filename in files:
                png = images(filename)
                check(png[:8] == bytes.fromhex("89504e470d0a1a0a"), filename)
                check(unpack_from(">II", png, 16) == unpack_from("<HH", resource, 4), filename)
                pngs.add(filename)
    check(seen == records.keys(), "unreferenced records")
    print("bytes, entries, placements, bindings, PNGs checked, tail:",
          len(data), len(records), len(rows), bindings, len(pngs), len(data) - end)


def main(folder):
    archive = pinned(folder / "tech.zip", "d190d4f7850264ad213dcc5bf0c44b140a70246da363c3fdb5e7d803a40d2f84")
    tech = pinned(folder / "tech-hud-vi.bin", "6499c8028245a4c6f0a5b2f352fabb14f639667a4587af0c587d67e94bfe135b")
    base = "redmi-watch-5-active-tech-hud-vi/src/watchface/"
    with ZipFile(BytesIO(archive)) as z:
        compare(z.read(base + "tech_hud_vi.fprj"), tech, lambda name: z.read(base + "images/" + name))
    xml = pinned(folder / "n.fprj", "6b67d11894d2c34b2b628f809b27087a8f6db9d36e759ffe005e1ee120db72b3")
    binary = pinned(folder / "n.bin", "23d334eca378f97348413e93ff74424287b77e6c878b14c957326a150b0dbc9b")
    compare(xml, binary)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folder", type=Path)
    main(parser.parse_args().folder)
