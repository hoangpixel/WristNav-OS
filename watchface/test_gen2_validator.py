"""W0.7 tests use isolated synthetic sections. No installable file is assembled."""
from pathlib import Path
from struct import pack, pack_into
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gen2_validator as v
from gen2_encoder import encode


def table():
    # Only directory spans. Both dummy records and the tail lack descriptors.
    data = bytearray(332)
    data[:8] = bytes.fromhex("5aa5341200000100")
    pack_into("<I", data, 32, 320)
    for group in range(10):
        pack_into("<II", data, 176+8*group, 0 if group else 2, 288 if group else 256)
    for i in range(2):
        pack_into("<4I", data, 256+16*i, i, 0, 288+i*16, 16)
    return data


def binding():
    arr = pack("<4BHHI", 40, 10, 12, 0, 12, 30, 0)
    widget = bytearray(20)
    widget[:4] = bytes.fromhex("08410311")
    pack_into("<I", widget, 8, 0x03000000)
    return {0: pack("<IHH8x", 0x07000000, 284, 355), 0x07000000: widget, 0x03000000: arr}


class Sections(unittest.TestCase):
    def test_empty_and_size(self):
        for data in (b"", bytes(v.LIMIT+1), bytes(255)):
            self.assertEqual(v.validate(data)["status"], "FAIL")

    def test_invalid_header(self):
        data = table()
        data[0] ^= 1
        self.assertEqual(v.validate(data)["error"], "container header")

    def test_valid_spans_in_isolation(self):
        self.assertEqual(len(v.assets.directory(table())[0]), 2)
        self.assertEqual(v.validate(table())["status"], "FAIL")

    def test_bounds_and_overlap(self):
        for pos, value, label in [(264, 321, "resource range"), (280, 300, "overlap or gap"),
                                  (268, 0, "resource range"), (176, 65, "table range"),
                                  (272, 0, "resource ID"), (32, 333, "tail boundary")]:
            with self.subTest(pos=pos):
                data = table()
                pack_into("<I", data, pos, value)
                self.assertEqual(v.validate(data)["error"], label)

    def test_missing_reference(self):
        for key in (0x07000000, 0x03000000):
            rows = binding()
            del rows[key]
            self.assertRaises(ValueError, v.widgets, rows, [])

    def test_coordinate_edges(self):
        rows = binding()
        self.assertEqual(v.widgets(rows, [])[0]["checked_rect"], [284, 355, 36, 30])
        for x, y in ((285, 355), (284, 356)):
            rows[0] = pack("<IHH8x", 0x07000000, x, y)
            self.assertRaisesRegex(ValueError, "bounds", v.widgets, rows, [])

    def test_right_anchor(self):
        rows = binding()
        rows[0x07000000][3] = 0x10
        self.assertEqual(v.widgets(rows, [])[0]["checked_rect"][0], 248)

    def test_source_warning(self):
        rows = binding()
        rows[0x07000000][:2] = bytes(2)
        warnings = []
        v.widgets(rows, warnings)
        self.assertIn("unverified source", warnings[0])

    def test_frame_count(self):
        frame = encode(1, 1, bytes(4))
        for count in (1, 43, 61, 62):
            desc = pack("<4BHHI", 40, count, 12, 0, 1, 1, len(frame)*count)
            record = desc + pack("<I", len(frame))*count + frame*count
            if count <= 61:
                self.assertEqual(len(list(v.frames(record, True))), count)
            else:
                self.assertRaises(ValueError, list, v.frames(record, True))
            self.assertRaises(ValueError, list, v.frames(record[:1]+b"\x02"+record[2:], True))
            self.assertRaises(ValueError, list, v.frames(record[:-1], True))

    def test_frame_budget(self):
        for size in (28, 65540):
            record = pack("<4BHHI", 40, 12, 0, 0, 1, 1, size)+bytes(size)
            self.assertRaises(ValueError, list, v.frames(record, False))

    def test_palette_and_huffman(self):
        frame = encode(1, 1, bytes(4))
        for offset in (21, 35, 37, len(frame)-1):
            bad = bytearray(frame)
            bad[offset] ^= 128
            self.assertRaises(ValueError, v.image, bad, 1, 1, False)
        self.assertRaises(ValueError, v.image, frame[:-4], 1, 1, False)

    def test_expansion_budget(self):
        frame = bytearray(encode(320, 1, bytes(1280)))
        frame[:4] = pack("<I", 1)
        frame[16:18] = pack(">H", 1)
        self.assertRaises(ValueError, v.image, frame, 1, 1, False)

    def test_zero_placement_and_orphan(self):
        rows = binding()
        rows[1] = bytes(16)
        rows[0x02000000] = bytes(12)
        warnings = []
        self.assertEqual(len(v.widgets(rows, warnings)), 1)
        self.assertEqual(len(warnings), 2)

    def test_indexed_alpha_and_strips(self):
        for h in (128, 129):
            image = bytes.fromhex("1234560077889980")*h
            result = v.image(encode(2, h, image, split=h > 128), 2, h, False)
            self.assertEqual(result["alpha"], [0, 128])
            self.assertEqual(result["strips"], 1+(h > 128))
            self.assertEqual(result["status"], "PASS")


if __name__ == "__main__":
    unittest.main()
