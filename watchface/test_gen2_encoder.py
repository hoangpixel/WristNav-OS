"""Original WristNav images. No network, package writer or external fixtures in CI."""
import argparse
from collections import Counter
from hashlib import sha256
from pathlib import Path
from random import Random
from statistics import median
import sys
from time import perf_counter
import tracemalloc
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gen2_assets as decoder
from gen2_audit import audit
from gen2_encoder import encode


def check(ok):
    if not ok:
        raise AssertionError("validation failed")


def fixtures():
    mint = bytes.fromhex("5dfcd4ff")
    clear = bytes.fromhex("17384700")
    shadow = bytes.fromhex("5dfcd480")

    def draw(w, h, fn):
        return b"".join(fn(x, y) for y in range(h) for x in range(w))

    def road(x, y):
        dx = abs(x-160-max(0, 180-y)//2)
        if dx <= 4:
            return mint
        if dx <= 8 or min(x%64, y%64) < 2:
            return bytes.fromhex("234651ff")
        return bytes.fromhex("081522ff")

    yield "route", 320, 385, draw(320, 385, road), False
    bars = [(4, 0, 24, 4), (24, 4, 28, 22), (24, 24, 28, 42),
            (4, 42, 24, 46), (0, 24, 4, 42), (0, 4, 4, 22), (4, 21, 24, 25)]
    for label, active in zip(("H1", "H8", "M2", "M5"), ("12", "0123456", "01346", "02356")):
        def digit(x, y):
            return mint if any(str(i) in active and l <= x < r and t <= y < b
                               for i, (l, t, r, b) in enumerate(bars)) else clear
        yield label, 28, 46, draw(28, 46, digit), False

    def battery(x, y):
        if x >= 44:
            return mint if 6 <= y < 14 else clear
        return mint if x < 29 or x >= 42 or y < 2 or y >= 18 else shadow

    def arrow(x, y):
        dx = abs(x-32)
        if dx <= y//2 and (y < 34 or dx < 6):
            return mint
        return shadow if dx <= 8 and y >= 34 else clear

    yield "battery", 48, 20, draw(48, 20, battery), False
    yield "arrow", 64, 64, draw(64, 64, arrow), False
    for h, n in [(127, 64), (128, 256), (129, 64), (256, 256), (385, 64)]:
        colors = [bytes((i, 255-i, i//2, i)) for i in range(n)]
        rgba = draw(32, h, lambda x, y: colors[(x+32*y) % n])
        yield f"ramp{n}-{h}", 32, h, rgba, h in (129, 256)
    gradient = draw(64, 64, lambda x, y: bytes((4*x, 4*y, 2*(x+y), 255)))
    yield "gradient", 64, 64, gradient, False


def differences(a, b):
    check(len(a) == len(b))
    return sum(a[i:i+4] != b[i:i+4] for i in range(0, len(a), 4))


def measure(fn):
    elapsed = []
    for _ in range(5):
        start = perf_counter()
        fn()
        elapsed.append(1000*(perf_counter()-start))
    tracemalloc.start()
    try:
        fn()
        return median(elapsed), tracemalloc.get_traced_memory()[1]
    finally:
        tracemalloc.stop()


def roundtrip(bench):
    digest = sha256()
    pixels = loss = errors = cases = 0
    for name, w, h, src, split in fixtures():
        png = decoder.png(w, h, src)
        rgba = decoder.read_png(png, w, h)
        check(rgba == src)
        if name == "gradient":
            # Explicit test-only RGB332 truncation of opaque input.
            rgba = bytes(v & (224, 224, 192, 255)[i%4] for i, v in enumerate(src))
        loss += differences(src, rgba)
        frame = encode(w, h, rgba, split=split)
        check(frame == encode(w, h, rgba, split=split))
        digest.update(frame)
        info, independent = audit(frame)
        count, bits, restored = decoder.decode(w, h, frame)
        check(info[:3] == (w, h, bits) and len(info[3]) == count == 1+split)
        check(independent == restored == rgba)
        result = decoder.read_png(decoder.png(w, h, restored), w, h)
        errors += differences(rgba, result)
        pixels += w*h
        cases += 1
        if bench:
            enc, em = measure(lambda: encode(w, h, rgba, split=split))
            dec, dm = measure(lambda: decoder.decode(w, h, frame))
            print(f"{name} | {len(png)} | {len(frame)} | {len(frame)/len(png):.3f} | "
                  f"{enc:.3f} | {dec:.3f} | {em} | {dm} | {bits} |")
    check((cases, pixels, errors, loss) == (13, 170304, 0, 4080))
    check(digest.hexdigest() == "41818c4a70a84031faa95b218aaea5a96a5c10ecf3acd740db2b46dc62f1723b")
    print(f"PASS {cases} images, {pixels} pixels, encoder errors {errors}, "
          f"normalization differences {loss}, SHA256 {digest.hexdigest()}")


def compare():
    for name, digest, size in [("tech-hud-vi.bin", decoder.TECH, 80460),
                               ("two-skies-pop.bin", decoder.SKIES, 449052)]:
        data = decoder.pinned(decoder.BUILD/"w05"/name, digest, size)
        records, tail = decoder.directory(data)
        counts = Counter()
        for key, record in [*records.items(), (0x02ffffff, tail)]:
            if key >> 24 not in (2, 3):
                continue
            for w, h, frame in decoder.frames(record, key >> 24 == 3):
                if frame[12:16] != bytes.fromhex("43082000"):
                    continue
                try:
                    info, pixels = audit(frame)
                except ValueError as exc:
                    if str(exc) != "short bitstream":
                        raise
                    info, pixels = audit(frame, probe_tail=True)
                    check(info[3] in ((-1,), (-2,)))
                count, bits, expected = decoder.decode(w, h, frame)
                check(info[:3] == (w, h, bits) and pixels == expected)
                counts[count, min(0, *info[3])] += 1
        print(name, counts)
        expected = ({(1, 0): 48, (1, -1): 2, (1, -2): 3} if digest == decoder.TECH
                    else {(1, 0): 1091, (1, -1): 14, (2, 0): 48})
        check(counts == expected)


class Offline(unittest.TestCase):
    def test_images(self):
        roundtrip(False)

    def test_invalid_input(self):
        for w, h, data in [(0, 1, b""), (321, 1, bytes(1284)), (1, 386, bytes(1544)),
                           (1, 1, b"abc"), (257, 1, b"".join(i.to_bytes(4, "big")
                                                             for i in range(257)))]:
            self.assertRaises(ValueError, encode, w, h, data)
        for h in (128, 257, 385):
            self.assertRaises(ValueError, encode, 1, h, bytes(4*h), split=True)

    def test_size_budget(self):
        data = b"".join(bytes((v, 0, 0, 255)) for v in Random(12).randbytes(320*385))
        self.assertRaises(ValueError, encode, 320, 385, data)

    def test_corruption(self):
        frame = encode(1, 1, bytes(4))
        start = 8+int.from_bytes(frame[32:36], "big")
        for pos in (0, 4, 11, 12, 19, 21, 29, 31, 35, 36, start, len(frame)-1):
            bad = bytearray(frame)
            bad[pos] ^= 128 if pos == len(frame)-1 else 1
            with self.subTest(pos=pos):
                self.assertRaises(ValueError, audit, bad)
        for cut in range(len(frame)):
            self.assertRaises(ValueError, audit, frame[:cut])

    def test_expansion_limit(self):
        frame = bytearray(encode(320, 1, bytes(1280)))
        frame[:4] = (1).to_bytes(4, "little")
        frame[16:18] = (1).to_bytes(2, "big")
        self.assertRaisesRegex(ValueError, "expansion limit", audit, frame)
        self.assertRaises(ValueError, decoder.decode, 1, 1, frame)

    def test_second_offset(self):
        frame = bytearray(encode(32, 129, bytes(32*129*4), split=True))
        frame[36:40] = frame[32:36]
        self.assertRaises(ValueError, audit, frame)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--bench", action="store_true")
    parser.add_argument("--compare", action="store_true")
    args = parser.parse_args()
    if args.compare:
        compare()
    if args.bench:
        roundtrip(True)
    if not (args.compare or args.bench):
        unittest.main(argv=[sys.argv[0]])
