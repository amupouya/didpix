"""Small independent fixtures for the real-evidence driver protocol."""

import os
import subprocess
import unittest
from pathlib import Path

import numpy as np
from common import native
from detect import didpix, opencv
from segment import counts

DRIVER = Path(os.environ.get("DIDPIX_VAL_DRIVER", "build/release/val/val_autolabel"))


class Replay(unittest.TestCase):
    def test_paired_boxes_empty_frame_and_nonintegral_edges(self):
        rows = np.float32(
            [
                [0.25, 0, 10.25, 10, 0.75, 0],
                [1.25, 0, 11.25, 10, 0.25, 0],
                [1.25, 0, 11.25, 10, 0.25, 1],
            ]
        )
        samples = [(1, 20, 20, rows[:0]), (2, 20, 20, rows)]
        ref = list(opencv(samples, 0.65))
        plain = list(didpix(DRIVER, samples, 0.65, False))
        voted = list(didpix(DRIVER, samples, 0.65, True))
        self.assertEqual(voted[0].shape, (0, 6))
        np.testing.assert_array_equal(plain[1], ref[1])
        np.testing.assert_array_equal(voted[1][0], [0.5, 0, 10.5, 10, 0.75, 0])
        np.testing.assert_array_equal(voted[1][1], rows[2])

    def test_mapping_excludes_outside_winner_and_keeps_channel_order(self):
        channels = np.arange(20, 30, dtype="=u4")
        x = np.zeros((2, 1000), dtype="=f4")
        x[:, 0] = 50
        x[0, 25] = 1
        data = channels.tobytes() + x.tobytes()
        np.testing.assert_array_equal(
            np.frombuffer(native(DRIVER, data, "mapped"), dtype="=u4"), [5, 0]
        )

    def test_crowd_and_inclusive_mask_cut(self):
        margin = np.full((256, 256), -1, dtype="=f4")
        margin[1, :3] = [0, 1, 1]
        pixels = np.frombuffer(
            native(DRIVER, margin.tobytes(), "segment", 0.5), dtype="u1"
        ).reshape(margin.shape)
        np.testing.assert_array_equal(pixels, margin >= 0)
        np.testing.assert_array_equal(
            counts(pixels[1, :4].astype(bool), np.uint8([1, 0, 255, 1])), [1, 1, 1]
        )

    def test_invalid_records_are_rejected(self):
        for args in [
            ("detect", 0.65, "plain"),
            ("mapped",),
            ("classify",),
            ("segment", 0.5),
        ]:
            with self.assertRaises(subprocess.CalledProcessError):
                native(DRIVER, b"bad", *args)
