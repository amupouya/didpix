"""Check comparison and failure semantics without timing any real code."""

import json
import unittest
from pathlib import Path
from unittest.mock import patch

from common.report import summarize
from common.run import ROOT, compare, kernels, scenarios


class Measurements(unittest.TestCase):
    @patch("common.run.invoke")
    def test_kernel_source_and_legacy_comparison(self, run):
        case = {
            "name": "Scan/32",
            "time_unit": "ns",
            "cpu_time": 23,
            "real_time": 33,
            "iterations": 9,
            "items_per_second": 1000,
        }
        source = "modules/mask/benches/edit_brush.cpp"
        run.side_effect = [
            json.dumps({"benchmarks": [dict(case, label=source)]}),
            json.dumps({"benchmarks": [case]}),
        ]
        rows = list(compare(Path("new/bench.modules.mask"), 1, 0.01, Path("before")))
        self.assertEqual(rows[0]["file"], source)
        self.assertEqual(rows[0]["times"], [23])

    @patch("common.run.invoke")
    def test_ambiguous_names_and_untrusted_output_paths_fail(self, run):
        case = {
            "name": "Scan/32",
            "time_unit": "ns",
            "cpu_time": 23,
            "real_time": 33,
            "iterations": 9,
            "items_per_second": 1000,
        }
        for cases in (
            [case, case],
            [dict(case, label="../../outside.cpp")],
            [dict(case, label="modules/io/benches/file.cpp")],
        ):
            run.return_value = json.dumps({"benchmarks": cases})
            with self.assertRaises(ValueError):
                kernels(Path("bench.modules.mask"), 0.01)

    def test_paired_median_is_not_ratio_of_medians(self):
        row = summarize(
            {
                "status": "passed",
                "times": [15, 20, 200],
                "clock": "cpu",
                "baseline": [{"cpu": n} for n in (10, 20, 100)],
            },
            10,
        )
        self.assertEqual(row["median_ns"], 20)
        self.assertEqual(row["mad_ns"], 5)
        self.assertEqual(row["change_pct"], 50)
        self.assertEqual(row["slower_pairs"], 2)
        self.assertTrue(row["regression"])

    def test_equal_limit_is_not_a_regression(self):
        row = summarize(
            {
                "status": "passed",
                "times": [110],
                "clock": "cpu",
                "baseline": [{"cpu": 100}],
            },
            10,
        )
        self.assertFalse(row["regression"])

    @patch("common.run.kernels")
    def test_order_alternates_and_mismatches_fail(self, kernels):
        actual = Path("now/bench")
        baseline = Path("old")
        kernels.return_value = {"size/4": {"cpu": 5, "wall": 7}}
        result = list(compare(actual, 2, 0.1, baseline))
        self.assertEqual(
            [c.args[0] for c in kernels.call_args_list],
            [actual, baseline / "bench", baseline / "bench", actual],
        )
        self.assertEqual(result[0]["times"], [5, 5])
        kernels.side_effect = [{"a": {}}, {"b": {}}]
        with self.assertRaises(ValueError):
            list(compare(actual, 1, 0.1, baseline))

    @patch("common.run.invoke")
    def test_warmup_failure_cannot_be_averaged_away(self, run):
        prefix = f"DIDPIX_SAMPLE\t{ROOT}/apps/example/tests/view.cpp\tView.First\t"
        run.return_value = f"{prefix}7\tfailed\n{prefix}11\tpassed"
        (row,) = scenarios(Path("suite"), 1)
        self.assertEqual(row["file"], "apps/example/tests/view.cpp")
        self.assertEqual(row["status"], "failed")
        self.assertEqual(summarize(row)["times"], [])
        with self.assertRaises(ValueError):
            list(scenarios(Path("suite"), 2))

    @patch("common.run.invoke")
    def test_skipped_and_uninstrumented_runs_cannot_pass(self, run):
        run.return_value = "No matching tests"
        with self.assertRaises(ValueError):
            list(scenarios(Path("suite"), 1))
        run.return_value = (
            f"DIDPIX_SAMPLE\t{ROOT}/modules/example/tests/a.cpp\tS.A\t21\tskipped\n" * 2
        )
        (row,) = scenarios(Path("suite"), 1)
        self.assertEqual(row["status"], "skipped")
