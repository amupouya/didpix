"""Evaluate frozen detections with the same class policy, cap and COCO split."""

import argparse
import json
import sys
from pathlib import Path
from time import perf_counter

import numpy as np

ROOT = Path(__file__).resolve().parents[2]
sys.path[:0] = [str(ROOT / "val"), str(ROOT / "apps/autolabel/val")]
import detect
from common import partition
from faster_coco_eval import COCO


def ultralytics(samples, threshold):
    import torch
    from ultralytics.utils.nms import nms_boxes

    for _, width, height, rows in samples:
        if not len(rows):
            yield rows
            continue
        # Separate classes on a grid wider than the largest image dimension.
        # float64 keeps offsets from erasing subpixel coordinates.
        x = torch.from_numpy(rows).double()
        boxes = x[:, :4] + x[:, 5:] * (max(width, height) + 1)
        indices = nms_boxes(boxes, x[:, 4], threshold, max_det=100)
        yield rows[indices.numpy()]


def main():
    p = argparse.ArgumentParser(description=__doc__)
    for k in ("driver", "predictions", "annotations", "output"):
        p.add_argument(k, type=Path)
    args = p.parse_args()
    gt = COCO(str(args.annotations))
    with np.load(args.predictions) as data:
        ids, rows, counts = data["ids"], data["rows"], data["lengths"]
    if (
        set(ids) != set(gt.imgs)
        or len(ids) != len(counts)
        or rows.shape != (sum(counts), 6)
        or rows.dtype != np.float32
        or not np.isfinite(rows).all()
        or (counts < 0).any()
    ):
        raise ValueError("Mismatched source evidence")
    samples = []
    cursor = 0
    for key, count, tune in zip(ids, counts, partition(ids), strict=True):
        im = gt.imgs[int(key)]
        if not tune:
            samples.append(
                (int(key), im["width"], im["height"], rows[cursor : cursor + count])
            )
        cursor += count
    evidence = {
        "images": len(samples),
        "candidates": sum(len(s[-1]) for s in samples),
        "iou": 0.65,
        "cap": 100,
        "results": {},
    }
    for name, run in (
        ("DidPix", lambda s: detect.didpix(args.driver, s, 0.65, False)),
        ("Vote", lambda s: detect.didpix(args.driver, s, 0.65, True)),
        ("OpenCV", lambda s: detect.opencv(s, 0.65)),
        ("Ultralytics", lambda s: ultralytics(s, 0.65)),
    ):
        list(run(samples[:4]))
        start = perf_counter()
        output = list(run(samples))
        elapsed = perf_counter() - start
        scores = detect.score(gt, samples, output)
        evidence["results"][name] = {**scores, "client_seconds": elapsed}
        print(name, scores["AP"], scores["AP50"], elapsed, flush=True)
        args.output.write_text(json.dumps(evidence, indent=2, allow_nan=False))


if __name__ == "__main__":
    main()
