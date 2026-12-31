"""One original ONNX session per job. Cache shared evidence, never human decisions."""

import tarfile
import zipfile
from pathlib import Path

import cv2
import numpy as np
from PIL import Image

SYNSETS = (
    "n01440764",
    "n02102040",
    "n02979186",
    "n03000684",
    "n03028079",
    "n03394916",
    "n03417042",
    "n03425413",
    "n03445777",
    "n03888257",
)


def normalize(rgb):
    x = (rgb.astype(np.float32) / 255 - np.float32([0.485, 0.456, 0.406])) / np.float32(
        [0.229, 0.224, 0.225]
    )
    return np.ascontiguousarray(x.transpose(0, 3, 1, 2))


def crop(photo):
    """Match the ImageNet resize and center crop for both archives."""
    photo = photo.convert("RGB")
    w, h = photo.size
    w, h = (256, int(h * 256 / w)) if w <= h else (int(w * 256 / h), 256)
    x, y = round((w - 224) / 2), round((h - 224) / 2)
    return np.asarray(
        photo.resize((w, h), Image.Resampling.BILINEAR).crop((x, y, x + 224, y + 224))
    )


def classify(net, src, dst, split="val"):
    names = [s.split()[0] for s in (src / "synset.txt").read_text().splitlines()]
    allowed = [names.index(s) for s in SYNSETS]
    ids, truth, batch, logits = [], [], [], []

    def flush():
        logits.append(net.run(["output"], {"input": normalize(np.stack(batch))})[0])
        batch.clear()

    with tarfile.open(src / "imagenette2-160.tgz", "r|gz") as archive:
        for entry in archive:
            p = Path(entry.name)
            if not entry.isfile() or p.suffix != ".JPEG" or p.parts[1] != split:
                continue
            with Image.open(archive.extractfile(entry)) as photo:
                batch.append(crop(photo))
            ids.append(p.name)
            truth.append(SYNSETS.index(p.parent.name))
            if len(batch) == 8:
                flush()
    if batch:
        flush()
    np.savez(dst, ids=ids, truth=truth, allowed=allowed, logits=np.concatenate(logits))


def images(src, count):
    with zipfile.ZipFile(src / "val2017.zip") as archive:
        paths = sorted(p for p in archive.namelist() if p.endswith(".jpg"))
        if count > len(paths):
            raise ValueError("Insufficient COCO images")
        for index, path in enumerate(paths[:count]):
            if index % 250 == 0:
                print(index, count, flush=True)
            data = np.frombuffer(archive.read(path), np.uint8)
            yield (
                int(Path(path).stem),
                cv2.imdecode(data, cv2.IMREAD_COLOR | cv2.IMREAD_IGNORE_ORIENTATION),
            )


def grid(side):
    levels = []
    for stride in (8, 16, 32):
        y, x = np.mgrid[: side // stride, : side // stride]
        levels.append(np.column_stack((x.ravel(), y.ravel(), np.full(x.size, stride))))
    return np.vstack(levels).astype("f")


def detect(net, src, dst):
    detect_images(net, images(src, 5000), dst)


def detect_images(net, samples, dst):
    # Decode once before either suppression implementation. Keep the winning
    # channel per anchor, exactly as in the YOLOX ONNX demo.
    side = 416
    anchors = grid(side)
    ids, lengths, rows = [], [], []
    canvas = np.empty((side, side, 3), np.uint8)
    for key, bgr in samples:
        h, w = bgr.shape[:2]
        ratio = min(side / w, side / h)
        nw, nh = int(w * ratio), int(h * ratio)
        canvas.fill(114)
        cv2.resize(bgr, (nw, nh), dst=canvas[:nh, :nw], interpolation=cv2.INTER_LINEAR)
        x = canvas.transpose(2, 0, 1)[None].astype("f", order="C")
        raw = net.run(["output"], {"images": x})[0][0]
        if raw.shape != (len(anchors), 85) or not np.isfinite(raw).all():
            raise ValueError("Invalid YOLOX output")
        cls = raw[:, 5:].argmax(1)
        score = raw[:, 4] * raw[np.arange(len(raw)), 5 + cls]
        keep = score >= 0.01
        a = anchors[keep]
        center = (raw[keep, :2] + a[:, :2]) * a[:, 2:]
        half = np.exp(raw[keep, 2:4]) * a[:, 2:] * 0.5
        lo = np.maximum(0, (center - half) / ratio)
        hi = np.minimum(np.float32([w, h]), (center + half) / ratio)
        valid = (hi > lo).all(1)
        out = np.column_stack((lo, hi, score[keep], cls[keep])).astype("f")[valid]
        ids.append(key)
        lengths.append(len(out))
        rows.append(out)
    np.savez(dst, ids=ids, lengths=lengths, rows=np.concatenate(rows))


def segment(net, src, dst):
    segment_images(net, images(src, 512), dst)


def segment_images(net, samples, dst):
    ids, margins = [], []
    for key, bgr in samples:
        rgb = cv2.resize(bgr, (256, 256))[:, :, ::-1]
        logits = net.run(["out"], {"input": normalize(rgb[None])})[0][0]
        if logits.shape != (21, 256, 256):
            raise ValueError("Expected VOC logits")
        # Positive when person wins. Do not retain the 20 other full planes.
        margins.append(logits[15] - np.maximum(logits[:15].max(0), logits[16:].max(0)))
        ids.append(key)
    np.savez(dst, ids=ids, margin=np.stack(margins))
