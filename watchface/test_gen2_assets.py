"""Local Gen2 checks. Only the integration tests need pinned data under build/w05."""
from io import BytesIO
from pathlib import Path
import runpy
from struct import pack
import unittest
from zipfile import ZipFile
import zlib

codec = runpy.run_path(str(Path(__file__).with_name("gen2_assets.py")))
folder = codec["BUILD"] / "w05"


class Bounds(unittest.TestCase):
    def test_inflate_exact(self):
        self.assertEqual(codec["inflate"](zlib.compress(b"abc"), 3), b"abc")

    def test_inflate_overflow(self):
        self.assertRaises(ValueError, codec["inflate"], zlib.compress(bytes(10000)), 3)

    def test_inflate_truncated(self):
        self.assertRaises(ValueError, codec["inflate"], zlib.compress(b"abc")[:-1], 3)

    def test_inflate_trailing(self):
        self.assertRaises(ValueError, codec["inflate"], zlib.compress(b"abc") + b"x", 3)

    def test_max_budget(self):
        self.assertRaises(ValueError, codec["inflate"], b"", 385 * 1281 + 1)

    def test_dimensions(self):
        for pair in ((0, 1), (321, 1), (1, 386)):
            with self.subTest(pair=pair):
                self.assertRaises(ValueError, codec["dimensions"], *pair)

    def test_png_roundtrip(self):
        rgba = bytes(range(24))
        self.assertEqual(codec["read_png"](codec["png"](3, 2, rgba), 3, 2), rgba)

    def test_png_crc(self):
        image = codec["png"](1, 1, bytes(4))
        self.assertRaisesRegex(ValueError, "CRC", codec["read_png"], image[:-1] + b"x", 1, 1)

    def test_bad_tree(self):
        self.assertRaises(ValueError, codec["tree_bits"], bytes(4))

    def test_container_cut(self):
        self.assertRaises(ValueError, codec["directory"], bytes(255))

    def test_short_descriptor(self):
        self.assertRaises(ValueError, list, codec["frames"](bytes(11), False))

    def test_alpha_difference(self):
        result = codec["compare_pixels"](bytes(4), bytes((0, 0, 0, 1)))
        self.assertEqual((result["different"], result["alpha_changed"]), (1, 1))


@unittest.skipUnless((folder/"tech-hud-vi.bin").exists(), "Tech HUD fixture unavailable")
class TechHUD(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.data = codec["pinned"](folder/"tech-hud-vi.bin", codec["TECH"], 80460)
        cls.records, cls.tail = codec["directory"](cls.data)
        cls.bg = cls.records[0x02000000][12:]

    def test_digest(self):
        self.assertRaises(ValueError, codec["pinned"], folder/"tech-hud-vi.bin", "0"*64, 80460)

    def test_partial_container(self):
        self.assertRaises(ValueError, codec["directory"], self.data[:67792])

    def test_overlap(self):
        # Isolated copies in memory. No modified package is ever written.
        data = bytearray(self.data)
        data[280:284] = data[264:268]
        self.assertRaisesRegex(ValueError, "overlap", codec["directory"], data)

    def test_bad_sum(self):
        record = bytearray(self.records[0x03000000])
        record[12:16] = bytes(4)
        self.assertRaisesRegex(ValueError, "frame lengths", list, codec["frames"](record, True))

    def test_frame_fields(self):
        for pos, value, reason in [
            (0, bytes(4), "pixel size"), (8, bytes(4), "alignment"),
            (12, bytes(4), "image type"), (16, bytes(2), "dimension mismatch"),
            (20, pack(">H", 257), "palette"), (280, bytes(2), "strip geometry"),
            (284, bytes(4), "strip offsets"), (388, b"\0", "block control"),
        ]:
            with self.subTest(field=pos):
                frame = bytearray(self.bg)
                frame[pos:pos+len(value)] = value
                self.assertRaisesRegex(ValueError, reason, codec["decode"], 320, 385, frame)

    def test_pixels(self):
        source = codec["pinned"](folder/"tech.zip", codec["SOURCE"], 743209)
        with ZipFile(BytesIO(source)) as archive:
            r = codec["analyze"](self.data, archive)
        self.assertEqual((r["frames"], r["two_strips"]), (53, 0))
        self.assertEqual(r["comparison"]["exact"], 337348)
        self.assertEqual(r["comparison"]["different"], 0)
        self.assertEqual(r["assets"][0]["vs_design"]["different"], 22891)


@unittest.skipUnless((folder/"two-skies-pop.bin").exists(), "Two Skies fixture unavailable")
class TwoSkies(unittest.TestCase):
    def test_two_strips(self):
        data = codec["pinned"](folder/"two-skies-pop.bin", codec["SKIES"], 449052)
        r = codec["analyze"](data)
        self.assertEqual((r["frames"], r["rgba_frames"], r["two_strips"]), (1154, 1153, 49))
        self.assertFalse(r["assets"][-1]["rgba_decoded"])
        self.assertEqual(r["comparison"], {})


if __name__ == "__main__":
    unittest.main()
