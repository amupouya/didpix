"""Fit a category-conditioned spatial prior on ShapeNetPart's training split."""

import json

import h5py
import numpy as np
from heads import point_head
from scipy.ndimage import gaussian_filter


def records(src, split):
    for i in range(6 if split == "train" else 2):
        stem = f"{split}{i}"
        ids = json.loads((src / (stem + "_id2file.json")).read_text())
        with h5py.File(src / (stem + ".h5")) as h:
            assert len(ids) == len(h["label"])
            for start in range(0, len(ids), 32):
                sl = slice(start, start + 32)
                yield ids[sl], h["label"][sl, 0], h["data"][sl], h["seg"][sl]


def bins(points):
    local = points - points.min(axis=1, keepdims=True)
    loc = np.minimum(
        (16 * local / np.maximum(local.max(axis=1, keepdims=True), 1e-8)).astype(int),
        15,
    )
    return (loc[:, :, 0] * 16 + loc[:, :, 1]) * 16 + loc[:, :, 2]


def fit(src):
    hist = np.zeros((16, 4096, 50), np.float32)
    train = set()
    test = set().union(
        *(json.loads((src / f"test{i}_id2file.json").read_text()) for i in range(2))
    )
    for keys, category, points, labels in records(src, "train"):
        keep = np.array([k not in test for k in keys])
        train.update(k for k in keys if k not in test)
        category, points, labels = category[keep], points[keep], labels[keep]
        np.add.at(hist, (category[:, None], bins(points), labels), 1)
    prior = hist.sum(1)
    for category, counts in enumerate(hist):
        for part in np.flatnonzero(prior[category]):
            grid = counts[:, part].reshape(16, 16, 16)
            gaussian_filter(grid, 0.9, output=grid)
        counts += 1e-6 * prior[category] / prior[category].sum()
        counts /= counts.sum(1, keepdims=True)
    return train, hist.reshape(-1, 50), prior.argmax(1)


def measure(src):
    train, table, majority = fit(src)
    print("training shapes", len(train), flush=True)
    point_head(table)
    best = table.argmax(1)
    seen = set()
    with open("points.bin", "wb") as inp, open("reference.bin", "wb") as ref:
        for keys, category, points, truth in records(src, "test"):
            if (
                train.intersection(keys)
                or seen.intersection(keys)
                or len(set(keys)) != len(keys)
            ):
                raise ValueError("Repeated shape in test or overlap with training")
            seen.update(keys)
            indices = category[:, None] * 4096 + bins(points)
            indices.astype(np.float32).tofile(inp)
            naive = np.broadcast_to(majority[category, None], truth.shape)
            np.stack([truth, naive, best[indices]], axis=-1).astype("uint8").tofile(ref)
    print("test shapes", len(seen))
