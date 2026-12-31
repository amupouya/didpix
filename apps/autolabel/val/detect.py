"""Paired source-space box suppression, with the same candidates and output cap."""

import struct

import cv2
import numpy as np
from common import native, partition, save
from faster_coco_eval import COCO, COCOeval_faster

GRID = (0.45, 0.55, 0.65)


def opencv(samples, iou):
    for _, _, _, rows in samples:
        if not len(rows):
            yield rows
            continue
        boxes = rows[:, :4].copy()
        boxes[:, 2:] -= boxes[:, :2]
        keep = cv2.dnn.NMSBoxesBatched(
            boxes.tolist(),
            rows[:, 4].tolist(),
            rows[:, 5].astype(int).tolist(),
            0.0,
            iou,
        )
        yield rows[np.asarray(keep, dtype=int).reshape(-1)[:100]]


def didpix(driver, samples, iou, vote):
    for start in range(0, len(samples), 128):
        part = samples[start : start + 128]
        batch = bytearray()
        for key, w, h, rows in part:
            batch.extend(struct.pack("=4I", key, w, h, len(rows)))
            batch.extend(rows.tobytes())
        output = native(driver, batch, "detect", iou, "vote" if vote else "plain")
        offset = 0
        for _ in part:
            (n,) = struct.unpack_from("=I", output, offset)
            offset += 4
            if n > 100:
                raise ValueError("Invalid native proposal count")
            yield np.frombuffer(
                output, dtype="=f8", count=6 * n, offset=offset
            ).reshape(n, 6)
            offset += 48 * n
        if offset != len(output):
            raise ValueError("Unpaired detection output")


def score(gt, samples, outputs):
    cats = sorted(gt.cats)
    records = []
    for (key, w, h, _), pred in zip(samples, outputs, strict=True):
        for x, y, u, v, p, c in pred.tolist():
            if not (
                0 <= x < u <= w
                and 0 <= y < v <= h
                and 0 <= p <= 1
                and c.is_integer()
                and 0 <= c < len(cats)
            ):
                raise ValueError("Invalid box or class")
            records.append(
                {
                    "image_id": key,
                    "category_id": cats[int(c)],
                    "bbox": [x, y, u - x, v - y],
                    "score": p,
                }
            )
    ev = COCOeval_faster(gt, gt.loadRes(records), "bbox")
    ev.params.imgIds = [s[0] for s in samples]
    ev.evaluate()
    ev.accumulate()
    ev.summarize()
    # Standard area=all and maximum detections=100. Some categories can
    # lack positives on a slice, in which case COCO marks precision as -1.
    by_class = {}
    for i, category in enumerate(ev.params.catIds):
        values = ev.eval["precision"][:, :, i, 0, -1]
        valid = values[values >= 0]
        if len(valid):
            by_class[gt.cats[category]["name"]] = float(valid.mean())
    return {
        "by_class": by_class,
        **dict(
            zip(
                ["AP", "AP50", "AP75", "small", "medium", "large"],
                map(float, ev.stats[:6]),
                strict=True,
            )
        ),
        "proposals": len(records),
    }


def run(driver, archive, annotations, out):
    gt = COCO(annotations)
    ids, rows, lengths = archive["ids"], archive["rows"], archive["lengths"]
    if (
        len(ids) != 5000
        or set(ids) != set(gt.imgs)
        or rows.dtype != np.float32
        or rows.shape != (sum(lengths), 6)
        or len(lengths) != len(ids)
        or (lengths < 0).any()
        or not np.isfinite(rows).all()
    ):
        raise ValueError("Incomplete COCO evidence")
    samples = []
    pos = 0
    for key, n in zip(ids.tolist(), lengths.tolist(), strict=True):
        im = gt.imgs[key]
        samples.append((key, im["width"], im["height"], rows[pos : pos + n]))
        pos += n
    tune = partition(ids)
    fit = [s for s, t in zip(samples, tune) if t]
    test = [s for s, t in zip(samples, tune) if not t]
    trials = {}
    for iou in GRID:
        for name, output in [
            ("OpenCV", opencv(fit, iou)),
            ("DidPix", didpix(driver, fit, iou, False)),
            ("Vote", didpix(driver, fit, iou, True)),
        ]:
            result = score(gt, fit, output)
            print("calibration", name, iou, result["AP"], flush=True)
            trials.setdefault(name, []).append(dict(iou=iou, **result))
    chosen = {k: max(v, key=lambda row: row["AP"])["iou"] for k, v in trials.items()}
    save(out / "detect-policy.json", {"trials": trials, "chosen": chosen})
    results = {}
    for name, iou in [
        ("OpenCV", chosen["OpenCV"]),
        ("DidPix", chosen["DidPix"]),
        ("Vote", chosen["Vote"]),
        ("Previous", 0.45),
    ]:
        output = (
            opencv(test, iou)
            if name == "OpenCV"
            else didpix(driver, test, iou, name == "Vote")
        )
        results[name] = score(gt, test, output)
        print("evaluation", name, iou, results[name]["AP"], flush=True)
    return {
        "metric": "AP",
        "description": "YOLOX-Tiny · COCO val2017. Previous uses 0.45 NMS. Vote refines coordinates with same-class suppression witnesses at IoU ≥ 0.65. Each method sees identical model rows.",
        "comparison": ["Vote", "OpenCV"],
        "calibration": len(fit),
        "evaluation": len(test),
        "settings": chosen,
        "results": results,
    }
