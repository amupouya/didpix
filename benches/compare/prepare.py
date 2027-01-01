"""Build bounded CPU fixtures from the COCO inputs of apps/benchmark/val."""

import argparse
import hashlib
import json
import shutil
from pathlib import Path

import cv2
import numpy as np
import tifffile
from pycocotools import mask


def prepare(frames, annotations, out):
    cv2.setNumThreads(1)
    out.mkdir(parents=True, exist_ok=False)
    catalog = out / "annotations"
    catalog.mkdir()
    (out / "images" / "val2017").mkdir(parents=True)
    shutil.copyfile(annotations, catalog / "instances_val2017.json")
    images = np.memmap(frames, dtype="u1", mode="r", shape=(5000, 416, 416, 3))
    images[:64].tofile(out / "frames.bgr")
    png = out / "png"
    png.mkdir()
    for i, x in enumerate(images[:64]):
        if not cv2.imwrite(str(png / f"{i}.png"), x, [cv2.IMWRITE_PNG_COMPRESSION, 1]):
            raise OSError("Image encoding failed")
    gray = np.stack([cv2.cvtColor(x, cv2.COLOR_BGR2GRAY) for x in images[:100]])
    raster = gray.reshape(10, 10, 416, 416).transpose(0, 2, 1, 3).reshape(4160, 4160)
    tifffile.imwrite(
        out / "page.tiff",
        raster,
        tile=(128, 128),
        photometric="minisblack",
        metadata=None,
    )
    data = json.loads(annotations.read_bytes())
    sizes = {r["id"]: (r["height"], r["width"]) for r in data["images"]}
    by_image = []
    for row in sorted(data["annotations"], key=lambda row: row["image_id"]):
        h, w = sizes[row["image_id"]]
        x, y, a, b = row["bbox"]
        by_image.append(
            (
                row["image_id"],
                row["category_id"],
                x / w,
                y / h,
                (x + a) / w,
                (y + b) / h,
            )
        )
    np.asarray(by_image, "=f8").tofile(out / "groups")
    boxes = []
    masks = []
    for row in data["annotations"]:
        h, w = sizes[row["image_id"]]
        x, y, a, b = row["bbox"]
        if a <= 0 or b <= 0:
            continue
        # Common normalized coordinates allow comparison across different source sizes.
        boxes.append((x / w, y / h, (x + a) / w, (y + b) / h))
        if len(masks) < 1024:
            rle = mask.frPyObjects(row["segmentation"], h, w)
            if isinstance(rle, list):
                rle = mask.merge(rle)
            binary = mask.decode(rle)
            masks.append(
                cv2.resize(binary, (256, 256), interpolation=cv2.INTER_NEAREST)
            )
        if len(boxes) >= 1024:
            break
    if len(boxes) != 1024 or len(masks) != 1024:
        raise ValueError("Insufficient COCO annotations")
    np.asarray(boxes, "=f8").tofile(out / "boxes")
    np.stack(masks).tofile(out / "masks")
    # One million distinct, reproducible keys with 100,000 injected duplicate rows.
    keys = np.arange(1_000_000, dtype=np.uint64) * np.uint64(0x9E3779B97F4A7C15)
    np.concatenate((keys, keys[::10])).tofile(out / "keys")
    with (out / "sha256.txt").open("w") as log:
        for f in sorted(out.rglob("*")):
            if f.is_file() and f.name != "sha256.txt":
                with f.open("rb") as stream:
                    print(
                        hashlib.file_digest(stream, "sha256").hexdigest(),
                        f.relative_to(out),
                        file=log,
                    )


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("frames", "annotations", "output"):
        parser.add_argument(name, type=Path)
    args = parser.parse_args()
    prepare(args.frames, args.annotations, args.output)
