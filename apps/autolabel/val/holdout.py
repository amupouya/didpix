"""Frozen external checks. No fitting and no network or publication from this module."""

import json

import archives
import collect as inference
import cv2
import numpy as np
import suite
import voc
from common import digest, native, save

VOC = "VOCtest_06-Nov-2007.tar"
MASKS = "val-00000-of-00001.parquet"
IMAGENET = "imagenetv2-matched-frequency.tar.gz"


def eligible(hashes, prior):
    if len(set(hashes)) != len(hashes):
        raise ValueError("Repeated image within a holdout split")
    keep = np.array([key not in prior for key in hashes], dtype=bool)
    if not keep.any():
        raise ValueError("No unseen images")
    return keep


def classify_scores(driver, archive, prior):
    hashes, labels, values = archive["hashes"], archive["labels"], archive["logits"]
    if (
        values.shape != (10000, 1000)
        or values.dtype != np.float32
        or not np.isfinite(values).all()
        or len(hashes) != 10000
        or not np.array_equal(np.bincount(labels), np.full(1000, 10))
    ):
        raise ValueError("Invalid ImageNetV2 evidence")
    keep = eligible(hashes, prior)
    # Stable ties use the smaller channel index, as in the native ranking API.
    correct = np.zeros((2, 2), dtype=np.int64)
    for start in range(0, len(labels), 128):
        span = slice(start, start + 128)
        x = values[span][keep[span]]
        y = labels[span][keep[span]]
        oracle = np.argsort(-x, axis=1, kind="stable")[:, :5]
        predicted = np.frombuffer(
            native(driver, x.tobytes(), "imagenet"), dtype="=u4"
        ).reshape(-1, 5)
        if not np.array_equal(predicted, oracle):
            raise ValueError("ImageNet top-five ranking mismatch")
        for idx, ranks in enumerate((oracle, predicted)):
            correct[idx] += (
                (ranks[:, 0] == y).sum(),
                (ranks == y[:, None]).any(axis=1).sum(),
            )
    n = int(keep.sum())
    results = {
        name: {"Top1": a / n, "Top5": b / n, "correct": int(a)}
        for name, (a, b) in zip(("NumPy", "DidPix"), correct.tolist(), strict=True)
    }
    return {
        "metric": "Top1",
        "comparison": ["DidPix", "NumPy"],
        "calibration": 0,
        "evaluation": n,
        "description": "ImageNetV2 matched frequency. MobileNetV2 ranks all 1,000 channels. No project vocabulary or fitted head.",
        "settings": {"Excluded images": len(labels) - n},
        "results": results,
    }


def mask_scores(driver, archive, truth, prior):
    import segment

    hashes, labels = truth["hashes"], truth["labels"]
    values = archive["margin"]
    if (
        len(hashes) != 1449
        or labels.shape != (1449, 256, 256)
        or not np.array_equal(archive["ids"], np.arange(1, 1450))
        or values.shape != labels.shape
        or values.dtype != np.float32
        or not np.isfinite(values).all()
    ):
        raise ValueError("Invalid VOC mask evidence")
    keep = np.flatnonzero(eligible(hashes, prior))
    totals = np.zeros((2, 3), np.int64)
    for start in range(0, len(keep), 16):
        batch = keep[start : start + 16]
        result = native(driver, values[batch].tobytes(), "segment", 0.5)
        actual = np.frombuffer(result, dtype=np.uint8).reshape(len(batch), 256, 256)
        for i, pixels_out in zip(batch, actual, strict=True):
            reference = segment.reference(values[i], 0)
            if not np.array_equal(pixels_out, reference):
                raise ValueError("Native mask differs from OpenCV")
            totals[0] += segment.counts(reference, labels[i])
            totals[1] += segment.counts(pixels_out.astype(bool), labels[i])
    return {
        "metric": "IoU",
        "comparison": ["DidPix", "OpenCV"],
        "calibration": 0,
        "evaluation": len(keep),
        "description": "VOC 2012 validation. FCN-ResNet50 person masks at 256 × 256. Ignore void pixels and include negative images.",
        "settings": {"Margin": 0, "Excluded images": len(labels) - len(keep)},
        "results": dict(
            zip(("OpenCV", "DidPix"), map(segment.metrics, totals), strict=True)
        ),
    }


OUTPUTS = (
    "previous.json",
    "voc.npz",
    "voc-images.json",
    "mask-labels.npz",
    "masks.npz",
    "imagenet.npz",
)


def manifest(out, sources, provider):
    save(
        out / "evidence.json",
        {
            "inputs": sources,
            "model_provider": provider,
            "ort": suite.ort.__version__,
            "preprocessing_opencv": cv2.__version__,
            "extractors": {
                name: digest(suite.HERE / name)
                for name in ("collect.py", "archives.py")
            },
            "outputs": {name: digest(out / name) for name in OUTPUTS},
        },
    )


def collect(inputs, out, cuda):
    sources = suite.inputs_at(inputs)
    sources.update(suite.inputs_at(inputs, "holdout.sha256"))
    provider, load = suite.runtime(inputs, cuda)
    save(out / "previous.json", archives.previous(inputs))
    hashes = {}
    inference.detect_images(
        load("tiny.onnx"), archives.voc_images(inputs / VOC, hashes), out / "voc.npz"
    )
    save(out / "voc-images.json", hashes)
    archives.extract_masks(load("fcn.onnx"), inputs / MASKS, out)
    archives.imagenet(load("mobile.onnx"), inputs / IMAGENET, out)
    manifest(out, sources, provider)


def evaluate(driver, inputs, out):
    cv2.setNumThreads(1)
    evidence = json.loads((out / "evidence.json").read_text())
    for name in ("collect.py", "archives.py"):
        if digest(suite.HERE / name) != evidence["extractors"][name]:
            raise ValueError("External extraction changed. Recollect evidence.")
    if digest(inputs / VOC) != evidence["inputs"][VOC]:
        raise ValueError("VOC annotations changed")
    for name in OUTPUTS:
        if digest(out / name) != evidence["outputs"][name]:
            raise ValueError(f"Changed evidence: {name}")
    prior = set(json.loads((out / "previous.json").read_text()))
    sources = json.loads((out / "voc-images.json").read_text())
    unique = set(sources.values())
    if len(sources) != 4952 or len(unique) != 4952 or len(prior) != 18394:
        raise ValueError("Incomplete overlap check")
    excluded = {int(k) for k, v in sources.items() if v in prior}
    with np.load(out / "voc.npz") as data:
        if {int(k) for k in sources} != set(data["ids"]):
            raise ValueError("Mismatched image IDs")
        boxes = voc.evaluate(driver, data, inputs / VOC, excluded)
    with np.load(out / "masks.npz") as data, np.load(out / "mask-labels.npz") as labels:
        masks = mask_scores(driver, data, labels, prior)
        unique.update(labels["hashes"])
    with np.load(out / "imagenet.npz") as data:
        classes = classify_scores(driver, data, prior)
        unique.update(data["hashes"])
    count = len(unique - prior)
    return {
        "tasks": {"detection": boxes, "segmentation": masks, "classification": classes},
        "opencv": cv2.__version__,
        "provider": evidence["model_provider"],
        "limitations": [
            f"{count:,} distinct decoded images after excluding {len(unique & prior)} exact matches to {len(prior):,} prior images. Different tasks may share photographs.",
            "Pixel matching cannot detect all resized or re-encoded copies. Pretraining overlap has not been ruled out.",
            "This compares fixed postprocessing on the same ONNX outputs. No fitting, threshold search or latency comparison.",
            "COCO-style AP includes difficult VOC boxes. It is not the official VOC 2007 eleven-point score.",
            "No claim about prompt refinement, tracking, 3D or hosted backends.",
        ],
    }
