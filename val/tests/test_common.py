import tempfile
import unittest
from pathlib import Path

from common import partition, save
from report import render


class Validation(unittest.TestCase):
    def test_partition_is_order_independent_and_disjoint(self):
        keys = list(range(1000))
        forward = partition(keys)
        self.assertEqual(forward.tolist(), partition(keys[::-1])[::-1].tolist())
        self.assertTrue(forward.any() and not forward.all())
        for invalid in [[], [1], [1, 1], [1, "1"]]:
            with self.assertRaises(ValueError):
                partition(invalid)

    def test_nonfinite_cannot_replace_results(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "results.json"
            save(path, {"ok": 1})
            previous = path.read_bytes()
            with self.assertRaises(ValueError):
                save(path, {"AP": float("nan")})
            self.assertEqual(path.read_bytes(), previous)

    def test_escaped_report_keeps_negative_deltas(self):
        task = {
            "metric": "AP",
            "evaluation": 80,
            "calibration": 20,
            "settings": {},
            "comparison": ["B", "A"],
            "results": {
                "A": {"AP": 0.6, "by_class": {"cat": 0.6}},
                "B": {"AP": 0.4, "by_class": {"cat": 0.4}},
            },
        }
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "report.html"
            render(
                {
                    "tasks": {"test": task},
                    "app": "<script>",
                    "opencv": "4",
                    "provider": "cpu",
                    "evidence": "abc",
                    "limitations": ["x & y"],
                },
                path,
            )
            html = path.read_text()
            self.assertIn("-20.000", html)
            self.assertIn("x &amp; y", html)
            self.assertNotIn("<script>", html)
