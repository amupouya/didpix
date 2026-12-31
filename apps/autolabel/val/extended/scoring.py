"""Cross-check native output against independent references before reporting scores."""

import json
import subprocess
from pathlib import Path

import cv2
import numpy as np
from common import digest


def task(metric, description, count, results, *, fit=0, settings=None):
    return {
        "metric": metric,
        "description": description,
        "calibration": fit,
        "evaluation": count,
        "settings": settings or {},
        "results": results,
    }


def check_equal(actual, expected):
    if actual.shape != expected.shape or not np.array_equal(actual, expected):
        raise ValueError("Native output disagrees with reference")


def classification():
    with np.load("zero.npz") as archive:
        truth, scores = archive["truth"], archive["scores"]
    if (
        truth.shape != (3925,)
        or scores.shape != (3925, 10)
        or not np.isfinite(scores).all()
    ):
        raise ValueError("Invalid CLIP evidence")
    native = np.fromfile("zero.ids", dtype="u1")
    check_equal(native, scores.argmax(1))
    correct = int((native == truth).sum())
    score = {
        "Top-1": correct / len(native),
        "Correct": correct,
        "Errors": len(native) - correct,
    }
    return task(
        "Top-1",
        "Imagenette validation. Ten fixed text prompts, no target training. Both heads receive the same normalized CLIP embeddings.",
        len(native),
        {"AutoLabel ONNX": score, "NumPy cosine": score},
    )


def part_metrics(truth, predicted):
    table = np.bincount(
        50 * truth.astype(np.int32) + predicted, minlength=2500
    ).reshape(50, 50)
    tp = table.diagonal()
    union = table.sum(1) + table.sum(0) - tp
    return {
        "Point accuracy": float(tp.sum() / len(truth)),
        "Pooled part mIoU": float(np.mean(tp[union > 0] / union[union > 0])),
        "Points": len(truth),
    }


def spatial():
    ref = np.fromfile("reference.bin", dtype="u1").reshape(2874 * 2048, 3)
    native = np.fromfile("parts.ids", dtype="u1")
    check_equal(native, ref[:, 2])
    return task(
        "Point accuracy",
        "ShapeNetPart, known object category. Mean IoU pools each part across shapes. A learned spatial prior is compared with the most common part per category.",
        2874,
        {
            "AutoLabel spatial prior": part_metrics(ref[:, 0], native),
            "Category only": part_metrics(ref[:, 0], ref[:, 1]),
        },
        fit=12114,
        settings={
            "Training IDs excluded": 23,
            "Grid side": 16,
            "Points per shape": 2048,
        },
    )


def interactive(driver):
    iou = np.load("iou.npy")
    rows = np.loadtxt("clicks.txt")
    if iou.shape != (379, 3) or not np.all((iou >= 0) & (iou <= 1)):
        raise ValueError("Incomplete click evaluation")
    check_equal(rows[:, -1], iou[rows[:, 0].astype(int), rows[:, 3].astype(int)])
    raw = np.memmap("masks.bin", dtype="f4", mode="r", shape=(len(rows), 256, 256))
    if Path("masks.bin").stat().st_size != raw.nbytes:
        raise ValueError("Mismatched decoder count")
    with open("masks.bin", "rb") as src, open("masks.ids", "wb") as dst:
        subprocess.run([driver, "segment", "0.5"], stdin=src, stdout=dst, check=True)
    pixels = np.memmap("masks.ids", dtype="u1", mode="r").reshape(raw.shape)
    for start in range(0, len(raw), 16):
        check_equal(pixels[start : start + 16], raw[start : start + 16] >= 0)
    return task(
        "Mean IoU",
        "VOC 2012. Largest connected person region covering at least 1% of the image. Ground truth simulates the next click. Perfect masks stop early. IoU is measured at source resolution.",
        len(iou),
        {
            f"{i + 1} click budget": {
                "Mean IoU": float(values.mean()),
                "IoU ≥ 0.90": float((values >= 0.9).mean()),
                "Better than first": int((values > iou[:, 0]).sum()),
                "Worse than first": int((values < iou[:, 0]).sum()),
            }
            for i, values in enumerate(iou.T)
        },
        settings={
            "Encoder calls": len(iou),
            "Decoder calls": len(rows),
            "Negative clicks": int((rows[:, 6] == 0).sum()),
        },
    )


def tracking():
    counts = json.loads(Path("track.json").read_text())
    tp, fp, fn = map(counts.get, ("tp", "fp", "fn"))
    if tp + fp + counts["ignored"] != counts["rows"] or tp + fn != 18581:
        raise ValueError("Incomplete MOT17 coverage")
    return task(
        "Recall",
        "MOT17-02 sequence. Same boxes with different associations. Switches count adjacent matched observations only. Detection coverage belongs to the supplied tracker.",
        counts["frames"],
        {
            name: {
                "Precision": tp / (tp + fp),
                "Recall": tp / (tp + fn),
                "Missed": fn,
                "FP": fp,
                "Switches": counts[key],
            }
            for name, key in [
                ("Archived BoT-SORT", "switches"),
                ("Previous-frame IoU", "iou_switches"),
            ]
        },
        settings={
            "Consecutive pairs": counts["consecutive"],
            "Ignored boxes": counts["ignored"],
            "Identities": counts["tracks"],
        },
    )


def evaluate(segment, files, checksum):
    manifest = Path("evidence.json")
    evidence = json.loads(manifest.read_text())
    if evidence["inputs"] != digest(checksum) or evidence["files"] != {
        f: digest(f) for f in files
    }:
        raise ValueError("Evidence changed. Collect again in a fresh directory.")
    app = segment.with_stem(segment.stem + "_extended")
    runs = {
        mode: subprocess.check_output([app, mode], text=True).strip()
        for mode in ("clicks", "tracks", "parts", "zero")
    }
    data = {
        "opencv": cv2.__version__,
        "provider": evidence["provider"] + " encoders · CPU replay",
        "drivers": {p.name: digest(p) for p in (app, segment)},
        "native": runs,
        "tasks": {
            "zero-shot classification": classification(),
            "interactive masks": interactive(segment),
            "part segmentation": spatial(),
            "tracking": tracking(),
        },
        "limitations": [
            "CLIP and SlimSAM encoders run on the host. Native replay runs the CLIP head, checks prompt history and a single feature-cache example, and reproduces every 256 × 256 threshold mask. It does not execute SlimSAM via Local::Refine.",
            "The 3D model assumes aligned objects and known categories. It is not a general scene model.",
            "AutoLabel checks every supplied track extension and gap. The tracker itself is not rerun. These are diagnostic counts, not official MOTChallenge results.",
            *(f"{mode.title()} · {result}" for mode, result in runs.items()),
        ],
    }
    return data
