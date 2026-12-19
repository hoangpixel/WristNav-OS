"""Read-only observations on xag's Two Skies Pop sample, never a general parser."""
import argparse
from collections import Counter
from hashlib import sha256
import json
from pathlib import Path
from struct import unpack_from

SHA = "6a461ee1df39a0c23fa290a3b6678caf367d4a0a5eb3122d3dd1fe2b2a7c18f1"


def require(ok, message):
    if not ok:
        raise ValueError(message)


def examine(data, profile=None):
    require(len(data) == 449052 and sha256(data).hexdigest() == SHA, "Different sample")
    end = unpack_from("<I", data, 32)[0]
    groups = {}
    spans = []
    cursor = 256
    for group in range(10):
        count, start = unpack_from("<II", data, 176 + group*8)
        require(start == cursor, "Non-contiguous directory")
        records = {}
        for i in range(count):
            key, flags, offset, size = unpack_from("<4I", data, cursor)
            require(key == (group << 24) + i, "Unexpected index")
            require(size > 0 and offset + size <= end, "Unexpected interval")
            records[key] = (offset, size)
            spans.append((offset, offset + size))
            cursor += 16
        groups[group] = records
    for start, stop in sorted(spans):
        require(start == cursor, "Gap or overlap")
        cursor = stop
    require(cursor == end, "Different last boundary")
    print("Counts:", [len(group) for group in groups.values()])
    print("Intervals:", len(spans), "end:", end, "unclassified tail:", len(data)-end)

    placements = {}
    for offset, size in groups[0].values():
        require(size == 16, "Different placement size")
        key, x, y = unpack_from("<IHH", data, offset)
        if key in groups[7]:
            require(key not in placements and x < 320 and y < 385, "Check placement")
            placements[key] = (x, y)
    require(placements.keys() == groups[7].keys(), "Unmatched references")
    counts = Counter()
    for key, (offset, size) in groups[7].items():
        # Compare byte pairs literally, without assuming how FPRJ numbers are compiled.
        pair = data[offset:offset+2].hex()
        resource = unpack_from("<I", data, offset+8)[0]
        require(resource in groups[3], "Unmatched resource")
        counts[pair] += 1
        if size == 20 or pair == "2012":
            location = groups[3][resource][0]
            print("index, pair, xy, resource, dimensions:",
                  key & 0xffffff, pair, placements[key], resource & 0xffffff,
                  unpack_from("<HH", data, location+4))
    print("Leading pairs:", dict(counts))
    if profile is not None:
        sources = profile["redmi_watch_5_active"]
        print("Mi Create sources:", len(sources))
        for name in ("Hour", "Minute", "Second", "Day", "Week", "Month", "Year",
                     "Battery percent", "valid battery data", "invalid battery data"):
            code, = [item["id_fprj"] for item in sources if item["string"] == name]
            print(name, code, "pair count:", counts[code] if len(code) == 4 else "n/a")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("sample", type=Path)
    parser.add_argument("--sources", type=Path, help="Mi Create src/data/sources.json")
    args = parser.parse_args()
    profile = json.loads(args.sources.read_text(encoding="utf-8")) if args.sources else None
    examine(args.sample.read_bytes(), profile)
