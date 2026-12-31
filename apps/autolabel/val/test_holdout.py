"""Known-answer fixtures for external dataset interpretation and ranking."""

import io
import unittest
import xml.etree.ElementTree as ET

import archives
import holdout
import numpy as np
import voc
from common import native
from PIL import Image
from test_replay import DRIVER


class External(unittest.TestCase):
    def test_pixel_identity_uses_shape_and_excludes_prior_images(self):
        a = np.arange(12, dtype=np.uint8).reshape(2, 2, 3)
        seen = archives.pixels(a)
        other = archives.pixels(a.reshape(1, 4, 3))
        self.assertNotEqual(seen, other)
        self.assertEqual(
            holdout.eligible([other, seen], {seen}).tolist(), [True, False]
        )
        with self.assertRaises(ValueError):
            holdout.eligible([seen, seen], set())
        with self.assertRaises(ValueError):
            holdout.eligible([seen], {seen})

    def test_one_pixel_pascal_box_and_coco_synonyms(self):
        box = ET.fromstring(
            "<box><xmin>1</xmin><ymin>9</ymin><xmax>1</xmax><ymax>9</ymax></box>"
        )
        self.assertEqual(voc.box(box), [0, 8, 1, 1])
        rows = np.zeros((5, 6), dtype=np.float32)
        rows[:, 5] = [0, 4, 7, 57, 62]
        self.assertEqual(voc.remap(rows)[:, 5].tolist(), [14, 0, 17, 19])
        self.assertEqual(rows[1, 5], 4)
        rows[0, 5] = 80
        with self.assertRaises(ValueError):
            voc.remap(rows)

    def test_person_and_void_palette(self):
        # Pascal palette entries for person, void, dog and background.
        source = np.uint8([[[192, 128, 128], [224, 224, 192], [64, 0, 0], [0, 0, 0]]])
        data = io.BytesIO()
        Image.fromarray(source).save(data, format="PNG")
        labels = archives.voc_mask(data.getvalue())
        self.assertEqual(labels.shape, (256, 256))
        self.assertEqual(labels[0, ::64].tolist(), [1, 255, 0, 0])

    def test_full_ranking_includes_last_channel_and_stable_ties(self):
        logits = np.zeros((2, 1000), dtype="=f4")
        logits[0, [999, 421, 109]] = [8, 1, 1]
        ranks = np.frombuffer(native(DRIVER, logits.tobytes(), "imagenet"), dtype="=u4")
        self.assertEqual(ranks.tolist(), [999, 109, 421, 0, 1, 0, 1, 2, 3, 4])
