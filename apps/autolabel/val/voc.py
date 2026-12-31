"""VOC test annotations under the same COCO-style protocol as the previous run."""

import tarfile
import xml.etree.ElementTree as ET
from pathlib import Path

import detect
import numpy as np
from faster_coco_eval import COCO

# Map Pascal names to contiguous COCO head indices, not category IDs.
CHANNELS = {
    "aeroplane": 4,
    "bicycle": 1,
    "bird": 14,
    "boat": 8,
    "bottle": 39,
    "bus": 5,
    "car": 2,
    "cat": 15,
    "chair": 56,
    "cow": 19,
    "diningtable": 60,
    "dog": 16,
    "horse": 17,
    "motorbike": 3,
    "person": 0,
    "pottedplant": 58,
    "sheep": 18,
    "sofa": 57,
    "train": 6,
    "tvmonitor": 62,
}


def box(element):
    """Convert one-based inclusive Pascal coordinates to zero-based half-open XYWH."""
    xmin, ymin, xmax, ymax = (
        int(element.findtext(k)) for k in ("xmin", "ymin", "xmax", "ymax")
    )
    if xmin > xmax or ymin > ymax:
        raise ValueError("Inverted VOC bounds")
    return [xmin - 1, ymin - 1, xmax - xmin + 1, ymax - ymin + 1]


def annotations(path):
    images = []
    objects = []
    difficult = 0
    categories = [{"id": i, "name": k} for i, k in enumerate(CHANNELS, 1)]
    ids = {c["name"]: c["id"] for c in categories}
    with tarfile.open(path, "r:") as src:
        for entry in src:
            if not entry.name.endswith(".xml"):
                continue
            tree = ET.parse(src.extractfile(entry))
            key = int(Path(entry.name).stem)
            if int(Path(tree.findtext("filename")).stem) != key:
                raise ValueError("Mismatched VOC image")
            width = int(tree.findtext("size/width"))
            height = int(tree.findtext("size/height"))
            images.append({"id": key, "width": width, "height": height})
            for obj in tree.findall("object"):
                b = box(obj.find("bndbox"))
                difficult += int(obj.findtext("difficult"))
                objects.append(
                    {
                        "id": len(objects) + 1,
                        "image_id": key,
                        "category_id": ids[obj.findtext("name")],
                        "bbox": b,
                        "area": b[2] * b[3],
                        "iscrowd": 0,
                    }
                )
    if len(images) != 4952 or len({i["id"] for i in images}) != len(images):
        raise ValueError("Incomplete VOC test annotations")
    return COCO(
        {"images": images, "categories": categories, "annotations": objects}
    ), difficult


INDEX = np.full(80, -1, np.int32)
INDEX[list(CHANNELS.values())] = np.arange(len(CHANNELS))
INDEX.flags.writeable = False


def remap(rows):
    labels = rows[:, 5].astype(int)
    if not ((labels >= 0) & (labels < 80) & (labels == rows[:, 5])).all():
        raise ValueError("Invalid detector channel")
    eligible = INDEX[labels] >= 0
    mapped = rows[eligible]
    mapped[:, 5] = INDEX[labels[eligible]]
    return mapped


def evaluate(driver, archive, path, exclude):
    gt, difficult = annotations(path)
    ids, rows, n = archive["ids"], archive["rows"], archive["lengths"]
    if (
        len(ids) != len(gt.imgs)
        or set(ids) != set(gt.imgs)
        or len(n) != len(ids)
        or (n < 0).any()
        or rows.shape != (sum(n), 6)
        or rows.dtype != np.float32
        or not np.isfinite(rows).all()
    ):
        raise ValueError("Incomplete VOC predictions")
    samples = []
    start = 0
    for key, count in zip(ids.tolist(), n.tolist(), strict=True):
        if key not in exclude:
            info = gt.imgs[key]
            samples.append(
                (key, info["width"], info["height"], remap(rows[start : start + count]))
            )
        start += count
    samples.sort(key=lambda s: s[0])
    results = {}
    for name, iou in [
        ("OpenCV", 0.65),
        ("DidPix", 0.65),
        ("Vote", 0.65),
        ("Previous", 0.45),
    ]:
        output = (
            detect.opencv(samples, iou)
            if name == "OpenCV"
            else detect.didpix(driver, samples, iou, name == "Vote")
        )
        results[name] = detect.score(gt, samples, output)
        print(name, results[name]["AP"], flush=True)
    return {
        "metric": "AP",
        "description": "YOLOX-Tiny on VOC 2007 test. COCO-style AP over 20 classes, including difficult objects. Previous uses 0.45 NMS. Both tuned methods use the frozen COCO setting.",
        "comparison": ["Vote", "OpenCV"],
        "calibration": 0,
        "evaluation": len(samples),
        "settings": {
            "NMS": 0.65,
            "Vote IoU": 0.65,
            "Difficult objects in source": difficult,
            "Excluded images": len(exclude),
        },
        "results": results,
    }
