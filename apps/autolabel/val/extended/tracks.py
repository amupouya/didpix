"""Frame-level diagnostics on archived MOT17 associations, not an official MOT score."""

import json
from pathlib import Path

import numpy as np
import pyarrow.parquet as pq
from scipy.optimize import linear_sum_assignment


def overlap(rows, boxes):
    gt = np.array([[r[k] for k in ("x", "y", "w", "h")] for r in rows]).reshape(
        -1, 1, 4
    )
    lo = np.maximum(gt[:, :, :2], boxes[:, :2])
    hi = np.minimum(gt[:, :, :2] + gt[:, :, 2:], boxes[:, :2] + boxes[:, 2:])
    intersection = np.maximum(hi - lo, 0).prod(-1)
    return intersection / (gt[:, :, 2:].prod(-1) + boxes[:, 2:].prod(-1) - intersection)


def match(iou):
    # An additional valid pair outweighs every possible change in total IoU.
    ok = iou >= 0.5
    i, j = linear_sum_assignment(
        np.where(ok, min(iou.shape) + 1 + iou, 0), maximize=True
    )
    mask = ok[i, j]
    return i[mask], j[mask]


def references(src, sequence):
    rows = pq.read_table(
        str(src / "boxes.parquet"),
        filters=[("sequence", "=", sequence)],
        use_threads=False,
    ).to_pylist()
    frames = [[] for _ in range(1 + max(r["frame"] for r in rows))]
    for row in rows:
        frames[row["frame"]].append(row)
    return frames


def measure(src):
    frames = references(src, "MOT17-02")
    data = np.loadtxt(str(src / "MOT17-02-FRCNN.txt"), delimiter=",")
    assert np.isfinite(data).all() and (data[:, 4:6] > 0).all()
    assert data[:, 0].min() == 1 and data[:, 0].max() == 600
    assert len(np.unique(data[:, :2], axis=0)) == len(data)
    summary = score(frames, data)
    print(summary)
    Path("track.json").write_text(json.dumps(summary))
    write_tracks(Path("tracks.txt"), frames, data)


def score(frames, data):
    last = {}
    previous = []
    serial = 0
    switches = 0
    tp = fp = fn = switch = ignored = pairs = 0
    if np.any(np.diff(data[:, 0]) < 0) or data[0, 0] < 1 or data[-1, 0] > len(frames):
        raise ValueError("Invalid tracking frame order")
    offsets = data[:, 0].searchsorted(np.arange(1, len(frames) + 2))
    for f, group in enumerate(frames):
        pred = data[offsets[f] : offsets[f + 1]]
        # Reassociate the exact same boxes using only the preceding frame.
        ids = np.arange(serial, serial + len(pred))
        serial += len(pred)
        left, right = match(overlap(previous, pred[:, 2:6]))
        for a, b in zip(left, right):
            ids[b] = previous[a]["id"]
        previous = [
            {"x": x, "y": y, "w": w, "h": h, "id": identity}
            for (_, _, x, y, w, h, *_), identity in zip(pred, ids)
        ]
        gt = [r for r in group if not r["ignore"]]
        other = [r for r in group if r["ignore"]]
        assert all(r["class_name"] == "pedestrian" for r in gt)
        i, j = match(overlap(gt, pred[:, 2:6]))
        tp += len(i)
        fn += len(gt) - len(i)
        remaining = np.ones(len(pred), bool)
        remaining[j] = False
        exclude = (overlap(other, pred[remaining, 2:6]) >= 0.5).any(axis=0)
        fp += int((~exclude).sum())
        ignored += int(exclude.sum())
        for a, b in zip(i, j):
            obj = gt[a]["track_id"]
            old, identity, prev_id = last.get(obj, (-2, None, None))
            if old == f - 1:
                pairs += 1
                switch += int(identity != pred[b, 1])
                switches += int(prev_id != ids[b])
            last[obj] = (f, pred[b, 1], ids[b])
    summary = {
        "frames": len(frames),
        "tracks": len(np.unique(data[:, 1])),
        "rows": len(data),
        "tp": tp,
        "fp": fp,
        "fn": fn,
        "ignored": ignored,
        "consecutive": pairs,
        "switches": switch,
        "iou_switches": switches,
    }
    return summary


def write_tracks(path, frames, data):
    with path.open("w") as out:
        ordered = data[data[:, 1].argsort(kind="stable")]
        for group in np.split(ordered, np.flatnonzero(np.diff(ordered[:, 1])) + 1):
            ident = group[0, 1]
            print(int(ident), len(group), file=out)
            for frame, _, x, y, w, h in group[:, :6]:
                f = int(frame) - 1
                print(
                    f,
                    round(frames[f][0]["timestamp"] * 1e9),
                    x,
                    y,
                    x + w,
                    y + h,
                    file=out,
                )
