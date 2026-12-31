"""Small independent checks for the optional external validation suite."""

import unittest
from contextlib import chdir
from pathlib import Path
from tempfile import TemporaryDirectory

import numpy as np
from association import persistent, select
from clicks import deepest
from common import digest, save
from parts import bins
from scoring import check_equal, check_paired, evaluate, part_metrics
from tracks import match, overlap
from zero import unit


class Metrics(unittest.TestCase):
    def test_detector_choice_requires_both_scenes_to_meet_precision(self):
        sparse = {"precision": [0.98, 0.96], "recall": [0.55, 0.59]}
        dense = {"precision": [0.99, 0.98], "recall": [0.7, 0.6]}
        unsafe = {"precision": [0.99, 0.94], "recall": [0.93, 0.98]}
        self.assertIs(select([sparse, unsafe, dense]), dense)
        with self.assertRaises(ValueError):
            select([unsafe])

    def test_offline_confirmation_retains_the_original_anchor(self):
        data = np.array([[1, 1], [1, 2], [2, 1], [3, 1], [3, 3]])
        np.testing.assert_array_equal(persistent(data, 3), [[1, 1], [2, 1], [3, 1]])
        with self.assertRaises(ValueError):
            persistent(np.array([[0, 1000000000]]), 2)

    def test_assignment_uses_cardinality_before_overlap(self):
        # Greedily taking the largest IoU leaves one object unmatched.
        i, j = match(np.array([[0.99, 0.5], [0.5, 0.49]]))
        self.assertEqual(list(zip(i, j)), [(0, 1), (1, 0)])

    def test_non_overlapping_and_empty_frames(self):
        gt = [{"x": 0, "y": 0, "w": 2, "h": 2}]
        boxes = np.array([[0, 0, 1, 2], [2, 0, 3, 1]])
        np.testing.assert_array_equal(overlap(gt, boxes), [[0.5, 0]])
        self.assertEqual(len(match(overlap([], boxes))[0]), 0)
        self.assertEqual(len(match(overlap(gt, boxes[:0]))[0]), 0)

    def test_center_and_empty_error_regions(self):
        score, point = deepest(np.ones((5, 5), bool))
        self.assertEqual(point, (2, 2))
        self.assertEqual(score, 3.0)
        self.assertEqual(deepest(np.zeros((1, 1), bool))[0], 0)

    def test_bins_clamp_the_upper_face_and_keep_degenerate_axes(self):
        points = np.array([[[1, 4, 0], [3, 4, 2], [2, 4, 1]]], np.float32)
        np.testing.assert_array_equal(bins(points), [[0, 15 * 256 + 15, 8 * 256 + 8]])
        np.testing.assert_array_equal(bins(points * 2 + 9), bins(points))

    def test_pooled_mean_excludes_only_globally_absent_parts(self):
        result = part_metrics(np.array([1, 1, 2]), np.array([1, 2, 2]))
        self.assertAlmostEqual(result["Point accuracy"], 2 / 3)
        self.assertAlmostEqual(result["Pooled part mIoU"], 0.5)

    def test_cosine_is_invariant_to_positive_rescaling(self):
        np.testing.assert_allclose(
            unit(np.array([[3.0, 4.0], [0.0, 9.0]])), [[0.6, 0.8], [0.0, 1.0]]
        )

    def test_replay_does_not_accept_broadcast_or_wrong_ids(self):
        for wrong in (np.array([[1, 2]]), np.array([1, 3])):
            with self.assertRaises(ValueError):
                check_equal(wrong, np.array([1, 2]))

    def test_paired_replay_rejects_replaced_native_scores(self):
        with TemporaryDirectory() as work:
            folder = Path(work)
            hashes = {}
            for name in ("association.json", "sam.json", "linked.txt"):
                (folder / name).write_bytes(b"observed")
                hashes[name] = digest(folder / name)
            previous = {"paired_evidence": hashes}
            check_paired(folder, previous)
            (folder / "sam.json").write_bytes(b"modified")
            with self.assertRaisesRegex(ValueError, "Native evidence changed"):
                check_paired(folder, previous)

    def test_tampering_stops_before_native_execution(self):
        with TemporaryDirectory() as work, chdir(work):
            data = Path("points.bin")
            data.write_bytes(b"one")
            save(
                Path("evidence.json"),
                {"inputs": digest(data), "files": {str(data): digest(data)}},
            )
            data.write_bytes(b"two")
            with self.assertRaisesRegex(ValueError, "Evidence changed"):
                evaluate(Path("no-drivers"), [str(data)], data)
