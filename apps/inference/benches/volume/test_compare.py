"""Check the real volume runner with small, deterministic sample logs."""

import json
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

import compare


class Volume(unittest.TestCase):
    def setUp(self):
        output = tempfile.TemporaryDirectory()
        self.addCleanup(output.cleanup)
        self.root = Path(output.name)
        for name in ("before", "after"):
            (self.root / f"{name}.scores").write_bytes(bytes(16 * 8))
            (self.root / f"{name}.rss").write_text("1234")
            (self.root / f"{name}.samples").write_text("8 10 20 31\n16 15 30 80\n")

    @patch.object(compare, "COUNT", 16)
    def test_order_and_stage_totals(self):
        order = ["before", "after"]
        results = compare.report(self.root, self.root, order)
        saved = json.loads((self.root / "results.json").read_text())
        self.assertEqual(saved["order"], order)
        self.assertEqual(len(saved["results"]["before"]["batches_us"]), 2)
        self.assertNotIn("batches_us", results["before"])
        self.assertEqual(results["after"]["read_decode_s"], 25e-6)
        self.assertEqual(results["after"]["dispatch_s"], 50e-6)
        self.assertEqual(results["after"]["seconds"], 80e-6)

    @patch.object(compare, "COUNT", 16)
    def test_bad_evidence(self):
        path = self.root / "before.samples"
        for log in ("8 1 1 2\n8 1 1 4", "8 1 -1 2\n16 1 1 4", "8 1 1 8\n16 1 1 6"):
            path.write_text(log)
            with self.assertRaises(ValueError):
                compare.read(self.root, "before")
        path.write_text("8 1 1 2\n16 1 1 4")
        (self.root / "before.scores").write_bytes(bytes([1]) * 128)
        with self.assertRaisesRegex(ValueError, "Different scores"):
            compare.report(self.root, self.root, ("after", "before"))

    @patch.object(compare, "COUNT", 16)
    def test_pair_ratios_and_cross_pair_drift(self):
        row = compare.read(self.root, "before")
        pairs = [
            {"before": dict(row, seconds=a), "after": dict(row, seconds=b)}
            for a, b in [(1, 2), (10, 5), (2, 1)]
        ]
        result = compare.summarize(pairs)
        self.assertEqual(result["median_change_pct"], -50)
        self.assertEqual(result["slower_pairs"], 1)
        for entry in pairs[-1].values():
            entry["score_sha256"] = "changed"
        with self.assertRaisesRegex(ValueError, "repetitions"):
            compare.summarize(pairs)
