"""Calibrate public pedestrian detections separately from the native association check."""

import subprocess
from pathlib import Path

import numpy as np
import pyarrow.parquet as pq
import tracks
from common import digest, save

CALIBRATION = ("MOT17-04", "MOT17-09")
EVALUATION = "MOT17-02"


def detections(src, name, sequence):
    table = pq.read_table(
        src / f"{name}.parquet",
        columns=["frame", "x", "y", "w", "h", "score"],
        filters=[("sequence", "=", sequence)],
        use_threads=False,
    )
    data = np.column_stack([column.to_numpy() for column in table.columns])
    if not len(data) or not np.isfinite(data).all() or (data[:, 3:5] <= 0).any():
        raise ValueError("Invalid public detection table")
    return data[data[:, 0].argsort(kind="stable")]


def coverage(frames, data):
    # Assign true positives before suppressing unmatched boxes in ignore regions.
    tp = fp = fn = 0
    bounds = data[:, 0].searchsorted(np.arange(len(frames) + 1))
    for f, group in enumerate(frames):
        truth = [r for r in group if not r["ignore"]]
        other = [r for r in group if r["ignore"]]
        boxes = data[bounds[f] : bounds[f + 1], 1:5]
        i, j = tracks.match(tracks.overlap(truth, boxes))
        tp += len(i)
        fn += len(truth) - len(i)
        unused = np.delete(boxes, j, axis=0)
        fp += int((tracks.overlap(other, unused) < 0.5).all(axis=0).sum())
    return tp / max(1, tp + fp), tp / (tp + fn)


def select(rows):
    # Maximize the worst recall subject to the same precision floor on both scenes.
    valid = [r for r in rows if min(r["precision"]) >= 0.95]
    if not valid:
        raise ValueError("No detector satisfies the calibration precision floor")
    return max(valid, key=lambda r: (min(r["recall"]), min(r["precision"])))


def calibrate(src):
    policy = []
    calibration = {seq: tracks.references(src, seq) for seq in CALIBRATION}
    for model in ("FRCNN", "SDP"):
        tables = {seq: detections(src, model, seq) for seq in CALIBRATION}
        for threshold in (0.4, 0.8, 0.95, 0.99, 0.999):
            results = [
                coverage(calibration[seq], data[data[:, 5] >= threshold])
                for seq, data in tables.items()
            ]
            policy.append(
                {
                    "model": model,
                    "threshold": threshold,
                    "precision": [v[0] for v in results],
                    "recall": [v[1] for v in results],
                }
            )
    return select(policy), policy


def link(driver, data):
    # IDs come exclusively from adjacent-frame C++ matching. No reference rows enter the process.
    rows = np.column_stack([data[:, 0] + 1, np.zeros(len(data)), data[:, 1:]])
    offsets = np.flatnonzero(np.diff(rows[:, 0])) + 1
    lines = []
    for group in np.split(rows, offsets):
        lines.append(f"{int(group[0, 0]) - 1} {len(group)}")
        for x, y, w, h in group[:, 2:6]:
            lines.append(f"{x} {y} {x + w} {y + h}")
    result = subprocess.check_output(
        [driver, "link"], input="\n".join(lines) + "\n", text=True
    )
    ids = np.fromstring(result, sep="\n", dtype=np.uint64)
    if len(ids) != len(rows) or not ids.all():
        raise ValueError("Missing linked detections")
    rows[:, 1] = ids
    if len(np.unique(rows[:, :2], axis=0)) != len(rows):
        raise ValueError("One identity assigned to multiple boxes")
    return rows


def persistent(rows, minimum):
    """Offline review can retain the complete track once it has enough consecutive support."""
    ids = rows[:, 1].astype(np.int64)
    if not len(ids) or ids.min() < 1 or ids.max() > len(rows) or minimum < 1:
        raise ValueError("Invalid track IDs or duration")
    return rows[np.bincount(ids)[ids] >= minimum]


def evaluate_sequence(driver, src, winner, seq):
    data = detections(src, winner["model"], seq)
    rows = link(driver, data[data[:, 5] >= winner["threshold"]])
    frames = tracks.references(src, seq)
    # Twelve contiguous observations span 367 ms at 30 FPS. No gaps are interpolated.
    stable = persistent(rows, 12)
    return (
        frames,
        stable,
        {"raw": tracks.score(frames, rows), "confirmed": tracks.score(frames, stable)},
    )


def measure(driver, src, out):
    for line in Path(__file__).with_name("detections.sha256").read_text().splitlines():
        checksum, name = line.split()
        if digest(src / name) != checksum:
            raise ValueError("Unknown tracking detections")
    winner, policies = calibrate(src)
    frames, stable, primary = evaluate_sequence(driver, src, winner, EVALUATION)
    tracks.write_tracks(out / "linked.txt", frames, stable)
    checks = subprocess.check_output([driver, "linked"], cwd=out, text=True).strip()
    other = {
        seq: evaluate_sequence(driver, src, winner, seq)[2]
        for seq in ("MOT17-11", "MOT17-13")
    }
    save(
        out / "association.json",
        {
            "calibration": policies,
            "winner": winner,
            "sequences": {EVALUATION: primary, **other},
            "checks": checks,
            "driver": digest(driver),
        },
    )
    print(primary, other, checks, flush=True)
