"""Binary person masks, excluding crowd pixels before any aggregation."""

import math

import cv2
import numpy as np
from common import native, partition, save
from pycocotools.coco import COCO


def truth(gt, key):
    info = gt.imgs[key]
    labels = np.zeros((info["height"], info["width"]), np.uint8)
    for ann in gt.imgToAnns[key]:
        if ann["category_id"] == 1:
            region = gt.annToMask(ann) > 0
            labels[region] = np.maximum(labels[region], 255 if ann["iscrowd"] else 1)
    return cv2.resize(labels, (256, 256), interpolation=cv2.INTER_NEAREST)


def counts(pred, labels):
    return np.array(
        [
            np.count_nonzero(pred & (labels == 1)),
            np.count_nonzero(pred & (labels == 0)),
            np.count_nonzero(~pred & (labels == 1)),
        ],
        dtype=np.int64,
    )


def metrics(totals):
    tp, fp, fn = map(int, totals)
    return {
        "IoU": tp / (tp + fp + fn),
        "Dice": 2 * tp / (2 * tp + fp + fn),
        "tp": tp,
        "fp": fp,
        "fn": fn,
    }


def reference(margin, level):
    return cv2.compare(margin, float(level), cv2.CMP_GE) != 0


def run(driver, archive, annotations, out):
    gt = COCO(str(annotations))
    ids, margin = archive["ids"], archive["margin"]
    if (
        margin.shape != (512, 256, 256)
        or margin.dtype != np.float32
        or not np.isfinite(margin).all()
        or ids.tolist() != sorted(gt.imgs)[:512]
    ):
        raise ValueError("Invalid mask evidence")
    tune = partition(ids)
    levels = (0, -0.5, 0.5, -1.0, 1.0, -2.0, 2.0)
    candidates = {level: np.zeros(3, dtype=np.int64) for level in levels}
    for i in np.flatnonzero(tune):
        labels = truth(gt, ids[i])
        for level in levels:
            candidates[level] += counts(reference(margin[i], level), labels)
    level = max(levels, key=lambda k: metrics(candidates[k])["IoU"])
    save(
        out / "segment-policy.json",
        {"level": level, "trials": {k: metrics(v) for k, v in candidates.items()}},
    )
    totals = np.zeros((3, 3), dtype=np.int64)
    evaluation = np.flatnonzero(~tune)
    for start in range(0, len(evaluation), 16):
        batch = evaluation[start : start + 16]
        result = native(
            driver, margin[batch].tobytes(), "segment", 1 / (1 + math.exp(-level))
        )
        actual = np.frombuffer(result, dtype=np.uint8).reshape(len(batch), 256, 256)
        for i, pixels in zip(batch, actual, strict=True):
            labels = truth(gt, ids[i])
            adjusted = reference(margin[i], level)
            if not np.array_equal(adjusted, pixels):
                raise ValueError("Native and reference mask disagree")
            for j, pred in enumerate(
                (reference(margin[i], 0), adjusted, pixels.astype(bool))
            ):
                totals[j] += counts(pred, labels)
    return {
        "metric": "IoU",
        "comparison": ["DidPix", "OpenCV"],
        "description": "FCN-ResNet50 · COCO person masks at 256 × 256. Crowd pixels excluded. Default uses a zero logit margin.",
        "calibration": int(tune.sum()),
        "evaluation": len(evaluation),
        "settings": {"margin": level},
        "results": dict(
            zip(("Default", "OpenCV", "DidPix"), map(metrics, totals), strict=True)
        ),
    }
