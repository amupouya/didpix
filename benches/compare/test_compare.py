"""Contract and failure checks for the independent comparison clients."""

import os
import subprocess
import tempfile
import unittest
from pathlib import Path

import numpy as np
from reference import conflicts, duplicates, masks
from report import checked, runtime, stream, suite
from run import CASES, check_fixtures, validate


class Temporary(unittest.TestCase):
    def setUp(self):
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.root = Path(directory.name)
        self.a = self.root / "input"
        self.b = self.root / "output"


class Comparisons(Temporary):
    def test_late_error_and_truncated_payload(self):
        a = np.zeros(300001, dtype="=f4")
        a.tofile(self.a)
        for x in (float("nan"), float("inf"), 0.001):
            a[-1] = x
            a.tofile(self.b)
            with self.assertRaises(ValueError):
                validate(self.a, self.b, "=f4", len(a), 1e-6)
        a[:-1].tofile(self.b)
        with self.assertRaises(ValueError):
            validate(self.a, self.b, "=f4", len(a), 1e-6)

    def test_exact_ids_do_not_pass_through_float(self):
        np.asarray([2**61], dtype="=u8").tofile(self.a)
        np.asarray([2**61 + 1], dtype="=u8").tofile(self.b)
        with self.assertRaises(ValueError):
            validate(self.a, self.b, "=u8", 1, 0)

    def test_fingerprint_changes(self):
        self.a.write_bytes(b"new input")
        (self.root / "sha256.txt").write_text("0" * 64 + " input\n")
        with self.assertRaises(ValueError):
            check_fixtures(self.root)

    def test_mask_oracle_handles_empty_and_half_pixel_center(self):
        m = np.zeros((2, 256, 256), np.uint8)
        m[1, 3, 2:4] = 1
        m.tofile(self.a)
        np.testing.assert_array_equal(
            masks(self.a, "numpy")(), [[0] * 7, [2, 2, 3, 4, 4, 3, 3.5]]
        )

    def test_pairs_preserve_original_positions(self):
        np.asarray([9, 3, 3, 9], dtype="=u8").tofile(self.a)
        np.testing.assert_array_equal(duplicates(self.a)(), [[0, 3], [1, 2]])
        np.asarray([3, 3, 3], dtype="=u8").tofile(self.a)
        with self.assertRaises(ValueError):
            duplicates(self.a)()

    def test_class_image_and_threshold_boundaries(self):
        rows = [
            [1, 1, 0, 0, 10, 1],
            [1, 1, 0, 0, 9, 1],
            [1, 2, 0, 0, 10, 1],
            [1, 1, 0, 0, 10, 1],
            [2, 1, 0, 0, 10, 1],
        ]
        np.asarray(rows, dtype="=f8").tofile(self.a)
        np.testing.assert_array_equal(conflicts("numpy", self.a)(), [0, 0, 0, 1, 0])


def sample(task, provider):
    _, units, _, count, tol, _ = CASES[task]
    return {
        "task": task,
        "provider": provider,
        "units": units,
        "values": count,
        "tolerance": tol,
        "max_error": 0,
        "times_ns": [[1, 2], [3, 4]],
    }


class Evidence(Temporary):
    def test_suite_requires_every_pair_once(self):
        rows = [sample(k, p) for k, case in CASES.items() for p in case[-1]]
        self.assertEqual(suite(rows), rows)
        for bad in (rows[:-1], rows + [rows[0]]):
            with self.assertRaises(ValueError):
                suite(bad)

    def test_invalid_times_and_errors(self):
        row = sample("iou", "numpy")
        for bad in (
            {"times_ns": [[1], [1]]},
            {"times_ns": [[1, 0], [1, 2]]},
            {"max_error": 1e-5},
            {"max_error": float("nan")},
        ):
            with self.assertRaises(ValueError):
                checked(row | bad)

    def test_tail_and_repeated_batch(self):
        rows = [
            sample("pipeline", "opencv_numpy")
            | {
                "first": i,
                "units": min(64, 5000 - i),
                "values": min(64, 5000 - i) * 416 * 416 * 3,
            }
            for i in range(0, 5000, 64)
        ]
        np.testing.assert_allclose(
            stream(rows), np.array([[1, 2], [3, 4]]) * len(rows) / 1e9
        )
        for bad in (rows[:-1], rows + [rows[-1]], rows[::-1]):
            with self.assertRaises(ValueError):
                stream(bad)

    def test_runtime_rejects_nonzero_mismatch_offset_and_wrong_tail(self):
        starts = np.arange(0, 3925, 8)
        sizes = np.minimum(8, 3925 - starts)
        rows = np.column_stack(
            (starts, sizes, starts + 1, starts + 2, starts * 0, sizes * 1000)
        )
        np.savetxt(self.a, rows, fmt="%d")
        self.assertEqual(runtime(self.a, "classify").shape, (491, 2))
        for column in (0, 1, 4, 5):
            bad = rows.copy()
            bad[-1, column] += 1
            np.savetxt(self.a, bad, fmt="%d")
            with self.assertRaises(ValueError):
                runtime(self.a, "classify")


@unittest.skipUnless(
    os.environ.get("DIDPIX_COMPARE_NATIVE"),
    "Set DIDPIX_COMPARE_NATIVE for integration checks",
)
class Driver(Temporary):
    def run_task(self, task, ok=True):
        result = subprocess.run(
            [os.environ["DIDPIX_COMPARE_NATIVE"], task, self.a, self.b],
            check=False,
            capture_output=True,
            input=b"r\nr\n",
        )
        self.assertEqual(result.returncode == 0, ok, result.stderr)
        if ok:
            self.assertEqual(len(result.stdout.splitlines()), 2)

    def test_iou_with_touching_and_contained_boxes(self):
        np.asarray([[0, 0, 2, 2], [2, 0, 3, 1], [0, 0, 1, 1]], dtype="=f8").tofile(
            self.a
        )
        self.run_task("iou")
        np.testing.assert_array_equal(
            np.fromfile(self.b, "=f8"), [1, 0, 0.25, 0, 1, 0, 0.25, 0, 1]
        )

    def test_incomplete_data_and_unknown_task(self):
        self.a.write_bytes(b"bad")
        for name in ("iou", "mask", "pack", "unknown"):
            self.run_task(name, False)

    def test_conflicts_use_only_prior_rows_in_one_image(self):
        rows = [
            [1, 1, 0, 0, 10, 1],
            [1, 1, 0, 0, 9, 1],
            [1, 2, 0, 0, 10, 1],
            [1, 1, 0, 0, 10, 1],
            [2, 1, 0, 0, 10, 1],
        ]
        np.asarray(rows, dtype="=f8").tofile(self.a)
        self.run_task("conflicts")
        np.testing.assert_array_equal(np.fromfile(self.b, "=u8"), [0, 0, 0, 1, 0])


if __name__ == "__main__":
    unittest.main()
