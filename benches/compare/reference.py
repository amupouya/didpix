"""Independent workers. Only requested providers are imported, before the clock starts."""

import io
import sys
from contextlib import redirect_stdout
from pathlib import Path
from time import perf_counter_ns

import numpy as np


def load_fiftyone():
    # ETA imports distutils. Bootstrap its replacement before importing FiftyOne.
    from importlib import import_module

    import_module("setuptools")
    import fiftyone as fo
    from fiftyone.utils.iou import compute_ious

    return fo, compute_ious


def iou(provider, path):
    boxes = np.fromfile(path, "=f8").reshape(-1, 4)
    if provider == "torchvision":
        import torch
        from torchvision.ops import box_iou

        torch.set_num_threads(1)
        t = torch.from_numpy(boxes)
        return lambda: box_iou(t, t).numpy()
    if provider == "fiftyone":
        fo, compute_ious = load_fiftyone()

        items = [
            fo.Detection(bounding_box=[x, y, u - x, v - y])
            for x, y, u, v in boxes.tolist()
        ]
        return lambda: np.asarray(compute_ious(items, items), dtype="=f8")
    xywh = boxes.copy()
    xywh[:, 2:] -= xywh[:, :2]
    if provider == "pycocotools":
        from pycocotools import mask

        crowd = np.zeros(len(boxes), np.uint8)
        return lambda: mask.iou(xywh, xywh, crowd)

    def numpy():
        x, y, u, v = boxes.T
        areas = (u - x) * (v - y)
        w = np.maximum(0, np.minimum.outer(u, u) - np.maximum.outer(x, x))
        h = np.maximum(0, np.minimum.outer(v, v) - np.maximum.outer(y, y))
        shared = w * h
        return shared / (np.add.outer(areas, areas) - shared)

    return numpy


def masks(path, provider):
    data = np.fromfile(path, "u1").reshape(-1, 256, 256)
    if provider == "opencv":
        import cv2

        cv2.setNumThreads(1)

        def opencv():
            result = np.zeros((len(data), 7))
            for i, x in enumerate(data):
                m = cv2.moments(x)
                area = m["m00"]
                if area:
                    left, top, w, h = cv2.boundingRect(x)
                    result[i] = (
                        area,
                        left,
                        top,
                        left + w,
                        top + h,
                        m["m10"] / area + 0.5,
                        m["m01"] / area + 0.5,
                    )
            return result

        return opencv
    positions = np.arange(256) + 0.5

    def summarize():
        x = data.sum(axis=1, dtype=np.uint32)
        y = data.sum(axis=2, dtype=np.uint32)
        count = x.sum(axis=1)
        out = np.column_stack(
            (
                count,
                (x > 0).argmax(1),
                (y > 0).argmax(1),
                256 - (x[:, ::-1] > 0).argmax(1),
                256 - (y[:, ::-1] > 0).argmax(1),
                x @ positions / np.maximum(count, 1),
                y @ positions / np.maximum(count, 1),
            )
        )
        out[count == 0] = 0
        return out

    return summarize


def transform(task, provider, path):
    src = np.fromfile(path, "u1").reshape(-1, 416, 416, 3)
    if task == "cast":
        dst = np.empty(src.shape, "=f4")

        def cast():
            np.copyto(dst, src)
            return dst

        return cast
    if task == "pack" and provider == "numpy":
        dst = np.empty((len(src), 3, 416, 416), "=f4")
        return lambda: np.multiply(
            src[..., ::-1].transpose(0, 3, 1, 2), np.float32(1 / 255), out=dst
        )
    import cv2

    cv2.setNumThreads(1)
    if task == "pack":
        return lambda: cv2.dnn.blobFromImages(src, 1 / 255, swapRB=True)
    dst = np.empty_like(src)
    if provider == "albumentations":
        import albumentations as A

        flip = A.HorizontalFlip(p=1)

        def augment():
            for i, img in enumerate(src):
                dst[i] = flip(image=img)["image"]
            return dst

        return augment

    def flip_cv():
        for img, view in zip(src, dst, strict=True):
            cv2.flip(img, 1, dst=view)
        return dst

    return flip_cv


def decode(task, provider, path):
    if task == "tiff":
        import tifffile

        data = path.read_bytes()
        return lambda: tifffile.imread(io.BytesIO(data), maxworkers=1)
    raw = [
        (path / f"{i}.png").read_bytes() for i in range(len(list(path.glob("*.png"))))
    ]
    if provider == "pillow":
        from PIL import Image

        dst = np.empty((len(raw), 416, 416, 3), dtype="u1")

        def pillow():
            for i, b in enumerate(raw):
                with Image.open(io.BytesIO(b)) as im:
                    dst[i] = np.asarray(im)
            return dst

        return pillow
    import cv2

    cv2.setNumThreads(1)
    sources = [np.frombuffer(b, np.uint8) for b in raw]
    if task == "png":
        dst = np.empty((len(raw), 416, 416, 3), dtype="u1")

        def opencv():
            for i, b in enumerate(sources):
                dst[i] = cv2.imdecode(b, cv2.IMREAD_COLOR_RGB)
            return dst

        return opencv
    if provider == "opencv_numpy":
        dst = np.empty((len(raw), 3, 416, 416), dtype="=f4")

        def opencv_numpy():
            for i, b in enumerate(sources):
                img = cv2.imdecode(b, cv2.IMREAD_COLOR)
                np.multiply(
                    img[:, ::-1, ::-1].transpose(2, 0, 1),
                    np.float32(1 / 255),
                    out=dst[i],
                )
            return dst

        return opencv_numpy

    def pipeline():
        frames = [cv2.flip(cv2.imdecode(b, cv2.IMREAD_COLOR), 1) for b in sources]
        return cv2.dnn.blobFromImages(frames, 1 / 255, swapRB=True)

    return pipeline


def catalog(provider, path):
    if provider == "datumaro":
        from datumaro.plugins.data_formats.coco.base import CocoInstancesBase

        def datumaro():
            samples = CocoInstancesBase(str(path))
            return np.asarray(
                sorted(
                    (im.attributes["id"], len({a.id for a in im.annotations}))
                    for im in samples
                ),
                dtype="=u8",
            )

        return datumaro
    from pycocotools.coco import COCO

    def coco():
        ds = COCO(str(path))
        return np.asarray(
            sorted((key, len(ds.imgToAnns[key])) for key in ds.imgs), dtype="=u8"
        )

    return coco


def duplicates(path):
    keys = np.fromfile(path, "=u8")

    def groups():
        # The fixture has groups of size one and two. Check this precondition.
        pos = np.argsort(keys, kind="stable")
        ordered = keys[pos]
        if np.any(ordered[:-2] == ordered[2:]):
            raise ValueError("Expected multiplicity at most two")
        k = np.flatnonzero(ordered[:-1] == ordered[1:])
        pairs = np.column_stack((pos[k], pos[k + 1]))
        return pairs[np.argsort(pairs[:, 0])].astype("=u8", copy=False)

    return groups


def conflicts(provider, path):
    rows = np.fromfile(path, "=f8").reshape(-1, 6)
    groups = np.split(rows, np.flatnonzero(np.diff(rows[:, 0])) + 1)
    if provider == "fiftyone":
        fo, compute_ious = load_fiftyone()

        samples = [
            [
                fo.Detection(label=str(label), bounding_box=[x, y, u - x, v - y])
                for _, label, x, y, u, v in g.tolist()
            ]
            for g in groups
        ]

        def fiftyone():
            return np.concatenate(
                [
                    np.triu(compute_ious(g, g, classwise=True) > 0.9, 1).sum(
                        0, dtype="=u8"
                    )
                    for g in samples
                ]
            )

        return fiftyone

    def numpy():
        results = []
        for g in groups:
            _, labels, x, y, u, v = g.T
            area = (u - x) * (v - y)
            w = np.maximum(0, np.minimum.outer(u, u) - np.maximum.outer(x, x))
            h = np.maximum(0, np.minimum.outer(v, v) - np.maximum.outer(y, y))
            shared = w * h
            same = np.equal.outer(labels, labels)
            matched = same & (shared / (np.add.outer(area, area) - shared) > 0.9)
            results.append(np.triu(matched, 1).sum(0, dtype="=u8"))
        return np.concatenate(results)

    return numpy


def prepare(task, provider, path):
    if task == "conflicts":
        return conflicts(provider, path)
    if task == "iou":
        return iou(provider, path)
    if task == "mask":
        return masks(path, provider)
    if task in ("cast", "pack", "flip"):
        return transform(task, provider, path)
    if task in ("png", "tiff", "pipeline"):
        return decode(task, provider, path)
    if task == "coco":
        return catalog(provider, path)
    if task == "duplicates":
        return duplicates(path)
    raise ValueError(task)


if __name__ == "__main__":
    task, provider, source, target = sys.argv[1:]
    with redirect_stdout(sys.stderr):
        op = prepare(task, provider, Path(source))
        for request in sys.stdin:
            if request.strip() != "r":
                raise ValueError("Unexpected request")
            t = perf_counter_ns()
            result = op()
            elapsed = perf_counter_ns() - t
            result.tofile(target)
            del result
            print(elapsed, file=sys.__stdout__, flush=True)
