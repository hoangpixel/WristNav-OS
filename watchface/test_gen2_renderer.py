"""No GUI, network, upstream packages or saved preview required."""
from datetime import datetime, timedelta
import json
from pathlib import Path
import sys
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gen2_builder as builder
import gen2_renderer as renderer
from gen2_assets import read_png, png


def reference(background, text):
    """Design-space oracle. Explicit layout and raw glyphs, no JSON or Gen2."""
    hour, minute, weekday, day, month, battery = text.split()
    result = bytearray(background)
    for x, y, w, h, labels in (
        (60, 76, 44, 72, hour), (172, 76, 44, 72, minute),
        (32, 22, 40, 28, [weekday]), (92, 22, 16, 28, day),
        (136, 22, 16, 28, month), (216, 22, 16, 28, battery)
    ):
        for i, label in enumerate(labels):
            glyph = builder.glyph(label, w, h)
            for p, alpha in enumerate(glyph[3::4]):
                if alpha == 255:
                    pos = ((y+p//w)*320+x+w*i+p%w)*4
                    result[pos:pos+4] = glyph[p*4:p*4+4]
    return bytes(result)


class Render(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        tmp = TemporaryDirectory()
        cls.addClassCleanup(tmp.cleanup)
        cls.path = Path(tmp.name)/"wristnav-v0.0.3.json"
        cls.model, cls.files = builder.build()
        cls.raw = (json.dumps(cls.model, indent=2, sort_keys=True)+"\n").encode()
        cls.path.write_bytes(cls.raw)
        for name, data in cls.files.items():
            (cls.path.parent/name).write_bytes(data)
        cls.face = renderer.Face(cls.path)
        cls.background = builder.background()

    def compare(self, when, battery, text):
        actual = self.face.render(when, battery)
        expected = reference(self.background, text)
        if actual != expected:
            self.fail(f"{text} pixel differences " + str(sum(
                actual[i:i+4] != expected[i:i+4] for i in range(0, len(actual), 4))))

    def test_codec_and_graphics(self):
        self.assertEqual(self.face.count, 29)
        self.assertEqual(len(self.face.layers), 7)
        originals = builder.originals()
        for name, asset in self.model["images"].items():
            for i, item in enumerate(asset["frames"]):
                _, _, pixels = renderer.decode(asset["width"], asset["height"], self.files[item["file"]])
                self.assertEqual(pixels, originals[name][i], item["file"])

    def test_preview_is_not_a_layer(self):
        real_decode = renderer.decode

        def poison(w, h, data):
            if data == self.files["preview-00.frame"]:
                return 1, 0, bytes(w*h*4)
            return real_decode(w, h, data)

        with patch.object(renderer, "decode", poison):
            face = renderer.Face(self.path)
        actual = face.render(datetime(2026, 9, 7, 18, 25), 85)
        self.assertEqual(actual, builder.originals()["preview"][0])
        self.assertNotEqual(actual, face.render(datetime(2026, 9, 7, 18, 26), 85))

    def test_transitions(self):
        pairs = [
            ("2026-12-20 08:09", "08 09 CN 20 12", "08 10 CN 20 12"),
            ("2026-12-20 23:59", "23 59 CN 20 12", "00 00 T2 21 12"),
            ("2026-04-30 23:59", "23 59 T5 30 04", "00 00 T6 01 05"),
            ("2027-02-28 23:59", "23 59 CN 28 02", "00 00 T2 01 03"),
            ("2028-02-28 23:59", "23 59 T2 28 02", "00 00 T3 29 02"),
            ("2028-02-29 23:59", "23 59 T3 29 02", "00 00 T4 01 03"),
            ("2027-12-31 23:59", "23 59 T6 31 12", "00 00 T7 01 01"),
        ]
        for start, before, after in pairs:
            when = datetime.fromisoformat(start)
            self.compare(when, 5, before+" 005")
            self.compare(when+timedelta(minutes=1), 5, after+" 005")

    def test_battery_and_static_map(self):
        for value in range(101):
            self.compare(datetime(2028, 2, 29, 9, 41), value, f"09 41 T3 29 02 {value:03d}")
        pixels = self.face.render(datetime.now(), 37)
        self.assertEqual(pixels[180*320*4:], self.background[180*320*4:])
        print("PASS W0.9 115 full-frame comparisons, 14168000 pixels, battery 0-100")

    def test_invalid(self):
        for value in (-1, 101, True, 2.5, "7", None):
            self.assertRaises(ValueError, self.face.render, datetime.now(), value)
        self.assertRaises(ValueError, self.face.render, None, 85)

    def test_png(self):
        pixels = self.face.render(datetime(2028, 2, 29, 9, 41), 72)
        self.assertEqual(read_png(png(320, 385, pixels), 320, 385), pixels)

    def test_alpha_and_order(self):
        canvas = bytearray(bytes([0, 100, 200, 255])*(320*385))
        renderer.blend(canvas, bytes([255, 0, 0, 128]), 1, 1, 319, 384)
        self.assertEqual(canvas[-4:], bytes([128, 50, 100, 255]))
        renderer.blend(canvas, bytes([0, 0, 0, 0]), 1, 1, 319, 384)
        self.assertEqual(canvas[-4:], bytes([128, 50, 100, 255]))
        renderer.blend(canvas, bytes([1, 2, 3, 255]), 1, 1, 319, 384)
        self.assertEqual(canvas[-4:], bytes([1, 2, 3, 255]))
        layers = self.face.layers
        with patch.object(self.face, "layers", list(reversed(layers))):
            self.assertEqual(self.face.render(datetime.now(), 0), self.background)

    def test_bounds(self):
        for x, y in ((-1, 0), (0, -1), (320, 0), (0, 385)):
            self.assertRaisesRegex(ValueError, "bounds", renderer.blend,
                                   bytearray(self.background), bytes(4), 1, 1, x, y)

    def test_manifest(self):
        for old, new in ((b'"id": 0,', b'"id": 1,'), (b'"array": 50331648', b'"array": 50331649'),
                         (b'"width": 320', b'"width": 319'), (b'UNKNOWN', b'VERIFIED')):
            self.assertIn(old, self.raw)
            try:
                self.path.write_bytes(self.raw.replace(old, new))
                self.assertRaisesRegex(ValueError, "unmodified", renderer.Face, self.path)
            finally:
                self.path.write_bytes(self.raw)

    def test_missing_truncated_corrupt(self):
        path = self.path.parent/"background-00.frame"
        original = self.files[path.name]
        try:
            path.unlink()
            self.assertRaises(FileNotFoundError, renderer.Face, self.path)
            for bad in (original[:-1], original+bytes(1), bytes(len(original))):
                path.write_bytes(bad)
                self.assertRaisesRegex(ValueError, "unexpected input", renderer.Face, self.path)
        finally:
            path.write_bytes(original)


if __name__ == "__main__":
    unittest.main()
