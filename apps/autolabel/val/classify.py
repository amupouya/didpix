"""Closed vocabulary classification and equal-data transfer probes."""

import cv2
import numpy as np
from common import native


def features(logits):
    centered = logits - logits.mean(axis=1, keepdims=True)
    return centered / np.maximum(np.linalg.norm(centered, axis=1, keepdims=True), 1e-8)


def ranked(driver, scores):
    raw = native(driver, np.ascontiguousarray(scores, dtype="f").tobytes(), "classify")
    values = np.frombuffer(raw, dtype=np.uint32)
    if not np.array_equal(values, scores.astype("f").argmax(1)):
        raise ValueError("Native class ranking differs")
    return values


def validate(data):
    ids, logits, y, allowed = (data[k] for k in ("ids", "logits", "truth", "allowed"))
    if (
        len(set(ids)) != len(ids)
        or logits.shape != (len(y), 1000)
        or len(ids) != len(y)
        or set(y) != set(range(10))
        or len(allowed) != 10
        or len(set(allowed)) != 10
        or not ((allowed >= 0) & (allowed < 1000)).all()
        or not np.isfinite(logits).all()
    ):
        raise ValueError("Invalid classification evidence")
    return ids, logits, y, allowed


def run(driver, archive, fit, out):
    ids, logits, y, allowed = validate(archive)
    train_ids, train, target, channels = validate(fit)
    if (
        set(ids) & set(train_ids)
        or not np.array_equal(allowed, channels)
        or len(ids) != 3925
        or len(train_ids) != 9469
    ):
        raise ValueError("Overlapping, incomplete or incompatible Imagenette splits")
    cv2.setNumThreads(1)
    x = features(train)
    z = features(logits)
    # Both heads see the same training rows. No validation labels in the fit.
    svm = cv2.ml.SVM_create()
    svm.setKernel(cv2.ml.SVM_LINEAR)
    svm.setType(cv2.ml.SVM_C_SVC)
    svm.setC(1.0)
    svm.setTermCriteria(
        (cv2.TERM_CRITERIA_MAX_ITER | cv2.TERM_CRITERIA_EPS, 1000, 1e-5)
    )
    if not svm.train(x, cv2.ml.ROW_SAMPLE, target.astype(np.int32)):
        raise RuntimeError("OpenCV training failed")
    reference = svm.predict(z)[1].ravel().astype(int)
    # Solve one shared regularized normal system with ten right hand sides.
    weights = np.linalg.solve(x.T @ x + np.eye(x.shape[1]), x.T @ np.eye(10)[target])
    np.savez(out / "ridge.npz", weights=weights, channels=allowed)
    raw = native(
        driver,
        allowed.astype("=u4").tobytes() + logits.astype("=f4").tobytes(),
        "mapped",
    )
    closed = np.frombuffer(raw, dtype="=u4")
    cv = np.array(
        [cv2.minMaxLoc(row.reshape(1, -1))[3][0] for row in logits[:, allowed]]
    )
    if not np.array_equal(closed, cv):
        raise ValueError("Closed-set rankings differ")
    fitted = ranked(driver, z @ weights)
    predictions = {
        "OpenCV mapped": cv,
        "DidPix mapped": closed,
        "OpenCV SVM": reference,
        "Ridge": fitted,
    }
    results = {}
    for name, p in predictions.items():
        right = y == p
        results[name] = {
            "accuracy": float(right.mean()),
            "correct": int(right.sum()),
            "per_class": [float(right[y == k].mean()) for k in range(10)],
        }
    np.savez(out / "ranked.npz", ids=ids, truth=y, **predictions)
    return {
        "metric": "accuracy",
        "comparison": ["DidPix mapped", "OpenCV mapped"],
        "description": "MobileNetV2 · Imagenette. Ten eligible labels from 1,000 channels. Only SVM and ridge use the training split.",
        "calibration": len(target),
        "evaluation": len(y),
        "settings": {
            "Unrestricted top-1 (%)": 100
            * float((logits.argmax(1) == allowed[y]).mean()),
            "ridge_only_correct": int(((fitted == y) & (reference != y)).sum()),
            "svm_only_correct": int(((fitted != y) & (reference == y)).sum()),
        },
        "results": results,
    }
