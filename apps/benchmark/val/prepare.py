"""Prepare the two pinned image streams once, in archive order, outside timing."""

import argparse
import hashlib
import tarfile
import zipfile
from pathlib import Path

import cv2
import numpy as np
from PIL import Image


def classification(archive):
    with tarfile.open(archive, "r|gz") as images:
        for entry in images:
            path = Path(entry.name)
            if not entry.isfile() or path.suffix != ".JPEG" or path.parts[1] != "val":
                continue
            with Image.open(images.extractfile(entry)) as source:
                image = source.convert("RGB")
                w, h = image.size
                w, h = (256, int(h * 256 / w)) if w <= h else (int(w * 256 / h), 256)
                x, y = round((w - 224) / 2), round((h - 224) / 2)
                resized = image.resize((w, h), Image.Resampling.BILINEAR)
                yield path.name, resized.crop((x, y, x + 224, y + 224)).tobytes()


def detection(archive):
    with zipfile.ZipFile(archive) as images:
        for key in images.namelist():
            if not key.endswith(".jpg"):
                continue
            data = np.frombuffer(images.read(key), dtype=np.uint8)
            pixels = cv2.imdecode(data, cv2.IMREAD_COLOR)
            h, w = pixels.shape[:2]
            scale = min(416 / w, 416 / h)
            nw, nh = int(w * scale), int(h * scale)
            frame = np.full((416, 416, 3), 114, dtype=np.uint8)
            frame[:nh, :nw] = cv2.resize(pixels, (nw, nh), interpolation=cv2.INTER_LINEAR)
            yield Path(key).stem, frame.tobytes()


def write(path, records, expected):
    ids = set()
    with path.open("xb") as data, path.with_suffix(".ids").open("x") as index:
        for key, pixels in records:
            if key in ids:
                raise ValueError(f"Repeated image ID {key}")
            ids.add(key)
            data.write(pixels)
            print(key, hashlib.sha256(pixels).hexdigest(), file=index)
    if len(ids) != expected:
        raise ValueError(f"Expected {expected} records, received {len(ids)}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("inputs", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    args.output.mkdir(parents=True, exist_ok=True)
    cv2.setNumThreads(1)
    write(args.output / "val.rgb", classification(args.inputs / "imagenette2-160.tgz"), 3925)
    write(args.output / "coco.bgr", detection(args.inputs / "val2017.zip"), 5000)
