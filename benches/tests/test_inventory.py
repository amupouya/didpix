"""Test source coverage without building native targets."""

import json
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory

from common.inventory import inventory, write_inventory


class Coverage(unittest.TestCase):
    def setUp(self):
        directory = TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.root = Path(directory.name)
        self.test = "apps/example/tests/view.cpp"
        self.bench = "apps/example/benches/view.cpp"
        (self.root / self.test).parent.mkdir(parents=True)
        (self.root / self.test).touch()

    def report(self, name, file, status="passed", **extra):
        folder = self.root / name
        folder.mkdir()
        row = dict(file=file, status=status, times=[1], **extra)
        (folder / "results.json").write_text(json.dumps({"rows": [row]}))
        return folder

    def test_present_and_measured_are_distinct(self):
        reports = [self.report("scenario", self.test)]
        self.assertEqual(inventory(self.root, reports)[0]["kernel"], "missing")
        (self.root / self.bench).parent.mkdir()
        (self.root / self.bench).touch()
        self.assertEqual(inventory(self.root, reports)[0]["kernel"], "unmeasured")
        reports.append(self.report("cpu", self.bench))
        reports.append(self.report("device", self.bench, "skipped"))
        rows = inventory(self.root, reports)
        self.assertEqual(rows[0]["kernel"], "failed")
        write_inventory(self.root / "summary", rows, reports)
        self.assertIn("0/1 kernels", (self.root / "summary/index.html").read_text())

    def test_unattributed_measurements_and_regressions_cannot_pass(self):
        report = self.report("bad", "../unrelated.cpp")
        with self.assertRaises(ValueError):
            inventory(self.root, [report])
        report = self.report("budget", self.test, regression=True)
        self.assertEqual(inventory(self.root, [report])[0]["scenario"], "over budget")
