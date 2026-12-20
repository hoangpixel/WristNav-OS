"""Self-contained W0.8 tests. Only separated in-memory assets and JSON."""
from copy import deepcopy
from hashlib import sha256
import json
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gen2_builder as b


class Model(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.design, cls.files = b.build()

    def setUp(self):
        self.model = deepcopy(self.design)

    def test_json_and_strict_roundtrip(self):
        text = json.dumps(self.model, indent=2, sort_keys=True)+"\n"
        self.assertEqual(b.validate(json.loads(text), self.files), (29, 290400))
        self.assertEqual(sha256(text.encode()).hexdigest(),
                         "ee948424c7b0ee8b579aecf6cd696c9fdebe710606247c8a9208ec73fb5da5a4")
        print("PASS W0.8 strict round-trip 29 frames, 290400 pixels")

    def test_reproducible(self):
        self.assertEqual(b.build(), (self.design, self.files))

    def test_layout(self):
        records = self.model["records"]
        self.assertEqual(sorted(r["slot"] for r in records), list(range(256, 528, 16)))
        self.assertEqual(len(set(r["id"] for r in records)), 17)
        end = 528
        for r in records:
            self.assertEqual(r["offset"], end)
            self.assertEqual(end % 4, 0)
            end += r["size"]
        self.assertEqual(end, 5760)
        self.assertEqual(end+self.model["images"]["preview"]["size"], 7068)
        for image in self.model["images"].values():
            n = len(image["frames"])
            cursor = 12+(4*n if n > 1 else 0)
            for frame in image["frames"]:
                self.assertEqual(frame["relative"], cursor)
                cursor += len(self.files[frame["file"]])
            self.assertEqual(cursor, image["size"])

    def test_digits_and_days(self):
        for name in ("large", "small", "week"):
            frames = self.model["images"][name]["frames"]
            self.assertEqual([r["label"] for r in frames],
                             list(b.DAYS if name == "week" else "0123456789"))
            self.assertEqual(len({r["sha256"] for r in frames}), len(frames))
        self.assertEqual({r["name"] for r in self.model["widgets"]},
                         {"background", "hour", "minute", "weekday", "day", "month", "battery"})

    def test_duplicate(self):
        self.model["records"][1]["id"] = 0
        self.assertRaisesRegex(ValueError, "duplicate", b.validate, self.model, self.files)

    def test_gap_overlap(self):
        for delta in (-4, 4, 1):
            self.model["records"][1]["offset"] = 544+delta
            self.assertRaisesRegex(ValueError, "gap or overlap", b.validate, self.model, self.files)

    def test_wrong_group_and_alignment(self):
        for bad in ({1: 16}, {0: 15}, {4 << 24: 16}):
            self.assertRaises(ValueError, b.layout, bad)

    def test_missing_reference(self):
        self.model["widgets"][1]["array"] = (3 << 24)+7
        self.assertRaisesRegex(ValueError, "array", b.check_widgets, self.model)

    def test_bounds(self):
        for x, y in ((233, 0), (0, 314)):
            self.model["widgets"][1].update(x=x, y=y)
            self.assertRaisesRegex(ValueError, "bounds", b.check_widgets, self.model)

    def test_missing_file(self):
        files = self.files.copy()
        del files["small-09.frame"]
        self.assertRaisesRegex(ValueError, "missing", b.validate, self.model, files)

    def test_wrong_dimensions_even_if_rehashed(self):
        files = dict(self.files)
        files["small-00.frame"] = files["large-00.frame"]
        self.assertRaises(ValueError, b.validate, b.plan(files), files)

    def test_wrong_pixels_even_if_rehashed(self):
        files = dict(self.files)
        files["small-00.frame"] = files["small-01.frame"]
        self.assertRaisesRegex(ValueError, "pixel mismatch", b.validate, b.plan(files), files)

    def test_missing_metadata(self):
        del self.model["metadata"]["header_identity"]
        self.assertRaisesRegex(ValueError, "metadata", b.validate, self.model, self.files)
        self.assertRaisesRegex(ValueError, "UNKNOWN", b.refuse_export, self.model)

    def test_export_always_blocked(self):
        self.assertRaisesRegex(ValueError, "UNKNOWN", b.refuse_export, self.model)
        for field in self.model["metadata"].values():
            field["status"] = "VERIFIED"
        self.assertRaisesRegex(ValueError, "unsupported", b.refuse_export, self.model)
        self.assertRaises(ValueError, b.validate, self.model, self.files)


if __name__ == "__main__":
    unittest.main()
