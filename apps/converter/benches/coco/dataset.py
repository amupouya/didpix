"""Pinned COCO val2017 detection boxes and an independent YOLO oracle."""

import hashlib
import json
import math
from collections import defaultdict
from pathlib import Path

DIGEST = "e8c7f7908f1d7278341fae127d0da654f102f11bd7b21d8aeefa635b8c810b6f"


def prepare(path, destination):
    payload = path.read_bytes()
    if hashlib.sha256(payload).hexdigest() != DIGEST:
        raise ValueError("Expected the original COCO instances_val2017.json")
    data = json.loads(payload)
    images = {item["id"]: item for item in data["images"]}
    classes = sorted(item["id"] for item in data["categories"])
    indices = {value: i for i, value in enumerate(classes)}
    rows = []
    expected = defaultdict(list)
    used = set()
    for obj in data["annotations"]:
        if obj["iscrowd"]:
            continue
        image = images[obj["image_id"]]
        used.add(image["id"])
        width, height = image["width"], image["height"]
        x, y, w, h = obj["bbox"]
        key = Path(image["file_name"]).with_suffix(".txt").name
        expected[key].append(
            (indices[obj["category_id"]], x, y, x + w, y + h, width, height)
        )
        rows.append({k: obj[k] for k in ("id", "image_id", "category_id", "bbox")})
    if (len(used), len(rows), len(classes)) != (4952, 36335, 80):
        raise ValueError("Unexpected COCO selection")
    # Keep authored boxes. The two apps use different mask and crowd policies.
    selection = {
        "images": [
            {k: image[k] for k in ("id", "width", "height", "file_name")}
            for image in images.values()
            if image["id"] in used
        ],
        "categories": data["categories"],
        "annotations": rows,
    }
    destination.write_text(
        json.dumps(selection, separators=(",", ":")), encoding="utf-8"
    )
    return expected


def verify(folder, expected):
    actual = {file.relative_to(folder).as_posix() for file in folder.rglob("*.txt")}
    if actual != expected.keys():
        raise ValueError(f"Different label files: {len(actual ^ expected.keys())}")
    worst = 0.0
    for name, objects in expected.items():
        lines = (folder / name).read_text(encoding="utf-8").splitlines()
        for line, row in zip(lines, objects, strict=True):
            category, x0, y0, x1, y1, width, height = row
            cls, cx, cy, w, h = map(float, line.split())
            if (
                cls != category
                or not all(map(math.isfinite, (cx, cy, w, h)))
                or w <= 0
                or h <= 0
            ):
                raise ValueError(f"Invalid label in {name}")
            edges = (
                (cx - w / 2) * width,
                (cy - h / 2) * height,
                (cx + w / 2) * width,
                (cy + h / 2) * height,
            )
            error = max(
                abs(a - b) for a, b in zip(edges, (x0, y0, x1, y1), strict=True)
            )
            # Six significant decimal digits in the reference give at most
            # 0.75e-6 * 640 pixels of edge error for this dataset.
            if error > 0.0005:
                raise ValueError(f"Wrong box in {name}: {error} pixels")
            worst = max(worst, error)
    return worst
