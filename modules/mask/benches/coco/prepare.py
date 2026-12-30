"""Prepare all COCO val2017 instance masks once, outside measurement."""

import argparse
import hashlib
import json
import struct
import zlib
from pathlib import Path

import numpy as np
from pycocotools import mask

DIGEST = "e8c7f7908f1d7278341fae127d0da654f102f11bd7b21d8aeefa635b8c810b6f"


def prepare(source, target):
    raw = source.read_bytes()
    if hashlib.sha256(raw).hexdigest() != DIGEST:
        raise ValueError("Expected COCO 2017 validation instance annotations")
    coco = json.loads(raw)
    images = {im["id"]: im for im in coco["images"]}
    pixels = 0
    with target.open("xb") as out:
        for obj in coco["annotations"]:
            im = images[obj["image_id"]]
            w, h = im["width"], im["height"]
            seg = obj["segmentation"]
            rle = mask.frPyObjects(seg, h, w)
            if isinstance(seg, list):
                rle = mask.merge(rle)
            data = mask.decode(rle)
            # Oracle is independent of both native implementations. Pixel
            # coordinates here refer to integer indices, before adding 0.5.
            xs = data.sum(axis=0, dtype=np.int64)
            ys = data.sum(axis=1, dtype=np.int64)
            area = int(xs.sum())
            bounds = [0] * 4
            if area:
                x = np.flatnonzero(xs)
                y = np.flatnonzero(ys)
                bounds = [x[0], y[0], x[-1] + 1, y[-1] + 1]
            compressed = zlib.compress(np.packbits(data, bitorder="little"), 1)
            out.write(
                struct.pack(
                    "<Q8I2Q",
                    obj["id"],
                    w,
                    h,
                    len(compressed),
                    area,
                    *bounds,
                    xs @ np.arange(w, dtype=np.int64),
                    ys @ np.arange(h, dtype=np.int64),
                )
            )
            out.write(compressed)
            pixels += w * h
    print(len(coco["annotations"]), pixels, target.stat().st_size)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("input", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    prepare(args.input, args.output)
