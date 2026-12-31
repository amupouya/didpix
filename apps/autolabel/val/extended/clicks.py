"""Simulate correction clicks on the largest connected person in each eligible VOC image."""

from io import BytesIO

import cv2
import numpy as np
import pyarrow.parquet as pq
from PIL import Image
from runtime import session


def targets(src):
    source = pq.ParquetFile(src.parent / "val-00000-of-00001.parquet")
    for group in source.iter_batches(8, use_threads=False):
        for row in group.to_pylist():
            mask = np.array(Image.open(BytesIO(row["mask"]["bytes"])).convert("RGB"))
            people = (mask == [192, 128, 128]).all(axis=2)
            if not people.any():
                continue
            _, labels, stats, _ = cv2.connectedComponentsWithStats(
                people.astype("uint8")
            )
            idx = 1 + stats[1:, cv2.CC_STAT_AREA].argmax()
            if stats[idx, cv2.CC_STAT_AREA] >= people.size * 0.01:
                img = Image.open(BytesIO(row["image"]["bytes"])).convert("RGB")
                yield img, labels == idx, ~(mask == [224, 224, 192]).all(axis=2)


def deepest(region):
    dist = cv2.distanceTransform(
        np.pad(region.astype("uint8"), 1), cv2.DIST_L2, cv2.DIST_MASK_PRECISE
    )
    score, point = cv2.minMaxLoc(dist)[1::2]
    return score, (point[0] - 1, point[1] - 1)


def measure(src, provider):
    cv2.setNumThreads(1)
    enc = session(src / "vision_encoder", provider)
    dec = session(src / "prompt_encoder_mask_decoder", provider)
    records = []
    with open("clicks.txt", "w") as log, open("masks.bin", "wb") as out:
        for index, (photo, truth, valid) in enumerate(targets(src)):
            w, h = photo.size
            rw, rh = [int(n * 1024 / max(w, h) + 0.5) for n in (w, h)]
            pixels = (
                np.asarray(
                    photo.resize((rw, rh), Image.Resampling.BILINEAR), np.float32
                )
                / 255
            )
            canvas = np.zeros((1, 3, 1024, 1024), np.float32)
            canvas[0, :, :rh, :rw] = (
                (pixels - [0.485, 0.456, 0.406]) / [0.229, 0.224, 0.225]
            ).transpose(2, 0, 1)
            embedding, pos = enc.run(None, {"pixel_values": canvas})
            if index == 0:
                embedding.tofile("embedding.bin")
            mask = np.zeros_like(truth)
            clicks, kinds, values = [], [], []
            for step in range(3):
                posdist, p = deepest(truth & ~mask)
                negdist, n = deepest(valid & ~truth & mask)
                if max(posdist, negdist) == 0:
                    break
                x, y = p if posdist >= negdist else n
                kinds.append(int(posdist >= negdist))
                clicks.append([x * rw / w, y * rh / h])
                scores, raw = dec.run(
                    None,
                    {
                        "input_points": np.float32([[clicks]]),
                        "input_labels": np.int64([[kinds]]),
                        "image_embeddings": embedding,
                        "image_positional_embeddings": pos,
                    },
                )
                logits = raw[0, 0, scores.ravel().argmax()]
                assert np.isfinite(logits).all() and np.isfinite(scores).all()
                logits.tofile(out)
                crop = cv2.resize(logits, (1024, 1024))[:rh, :rw]
                mask = cv2.resize(crop, (w, h)) > 0
                values.append((mask & truth).sum() / ((mask | truth) & valid).sum())
                print(index, w, h, step, x, y, kinds[-1], values[-1], file=log)
            records.append(values + [1.0] * (3 - len(values)))
            if index % 50 == 0:
                print(index, np.mean(records, axis=0), flush=True)
    np.save("iou.npy", records)
    print(len(records), np.mean(records, axis=0))
