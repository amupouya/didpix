"""Interleave one native and one independent worker. Persist evidence after every case."""

import argparse
import hashlib
import json
import os
import subprocess
import sys
import tempfile
from contextlib import contextmanager
from pathlib import Path

import numpy as np

# Input, logical work units, flat output dtype and length, absolute tolerance, external clients.
FRAMES = 64 * 416 * 416 * 3
CASES = {
    "cast": ("frames.bgr", FRAMES, "=f4", FRAMES, 0, ["numpy"]),
    "iou": (
        "boxes",
        1024**2,
        "=f8",
        1024**2,
        1e-12,
        ["numpy", "torchvision", "pycocotools", "fiftyone"],
    ),
    "mask": ("masks", 1024, "=f8", 1024 * 7, 1e-12, ["numpy", "opencv"]),
    "flip": (
        "frames.bgr",
        64,
        "u1",
        FRAMES,
        0,
        ["opencv", "albumentations", "opencv_cpp"],
    ),
    "pack": ("frames.bgr", 64, "=f4", FRAMES, 1.2e-7, ["numpy", "opencv"]),
    "png": ("png", 64, "u1", FRAMES, 0, ["opencv", "pillow"]),
    "tiff": ("page.tiff", 4160**2, "u1", 4160**2, 0, ["tifffile"]),
    "coco": (
        "annotations/instances_val2017.json",
        5000,
        "=u8",
        10000,
        0,
        ["pycocotools", "datumaro"],
    ),
    "conflicts": ("groups", 36781, "=u8", 36781, 0, ["numpy", "fiftyone"]),
    "duplicates": ("keys", 1100000, "=u8", 200000, 0, ["numpy"]),
    "pipeline": ("png", 64, "=f4", FRAMES, 1.2e-7, ["opencv", "opencv_numpy"]),
}


def validate(path, reference, dtype, count, tolerance):
    size = np.dtype(dtype).itemsize * count
    if path.stat().st_size != size or reference.stat().st_size != size:
        raise ValueError(f"Expected {size} output bytes")
    x, y = (np.memmap(p, dtype=dtype, mode="r") for p in (path, reference))
    worst = 0.0
    for i in range(0, count, 1 << 18):
        a, b = x[i : i + (1 << 18)], y[i : i + (1 << 18)]
        if tolerance:
            err = float(np.max(np.abs(a - b)))
            if not np.isfinite(err) or err > tolerance:
                raise ValueError(f"Output mismatch at block {i}, error {err}")
            worst = max(worst, err)
        elif not np.array_equal(a, b):
            raise ValueError(f"Output mismatch at block {i}")
    return worst


def high_water(pid):
    path = Path(f"/proc/{pid}/status")
    if path.exists():
        for row in path.read_text().splitlines():
            if row.startswith("VmHWM:"):
                return int(row.split()[1]) * 1024
    return None


@contextmanager
def worker(args, task, name, target):
    src = args.fixtures / CASES[task][0]
    env = dict(
        os.environ,
        OMP_NUM_THREADS="1",
        OPENBLAS_NUM_THREADS="1",
        MKL_NUM_THREADS="1",
        FIFTYONE_DISABLE_SERVICES="1",
        FIFTYONE_DO_NOT_TRACK="1",
        NO_ALBUMENTATIONS_UPDATE="1",
    )
    if name == "opencv_cpp":
        command = [args.binary, "direct_flip", src, target]
    elif name == "native":
        command = [args.binary, task, src, target]
    else:
        command = [
            sys.executable,
            Path(__file__).with_name("reference.py"),
            task,
            name,
            src,
            target,
        ]
        extra = args.paths.get(name)
        if extra:
            env["PYTHONPATH"] = os.pathsep.join([extra, env.get("PYTHONPATH", "")])
    with subprocess.Popen(
        command, env=env, text=True, stdin=subprocess.PIPE, stdout=subprocess.PIPE
    ) as process:
        try:
            yield process
        finally:
            process.stdin.close()
            if process.wait() != 0:
                raise RuntimeError(f"{name} worker failed")


def measure(args, task, provider, folder, *, frames=None):
    _, units, dtype, count, tolerance, _ = CASES[task]
    if frames is not None:
        if task != "pipeline" or not 1 <= frames <= 64:
            raise ValueError("Invalid pipeline batch")
        units, count = frames, frames * 416 * 416 * 3
    a, b = folder / "a", folder / "b"
    evidence = {
        "task": task,
        "provider": provider,
        "units": units,
        "values": count,
        "tolerance": tolerance,
        "max_error": 0,
        "times_ns": [[], []],
    }
    with (
        worker(args, task, "native", a) as native,
        worker(args, task, provider, b) as other,
    ):
        for i in range(args.repeat + 1):
            for j in (0, 1) if i % 2 else (1, 0):
                (a, b)[j].unlink(missing_ok=True)
                child = (native, other)[j]
                child.stdin.write("r\n")
                child.stdin.flush()
                duration = int(child.stdout.readline())
                if duration <= 0:
                    raise ValueError("Invalid duration")
                if i:
                    evidence["times_ns"][j].append(duration)
            err = validate(a, b, dtype, count, tolerance)
            evidence["max_error"] = max(err, evidence["max_error"])
        evidence["peak_rss_bytes"] = [high_water(p.pid) for p in (native, other)]
    return evidence


def check_fixtures(root):
    for line in (root / "sha256.txt").read_text().splitlines():
        expected, name = line.split(maxsplit=1)
        with (root / name).open("rb") as f:
            if hashlib.file_digest(f, "sha256").hexdigest() != expected:
                raise ValueError(f"Changed fixture {name}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for arg in ("binary", "fixtures", "output"):
        parser.add_argument(arg, type=Path)
    parser.add_argument("--repeat", type=int, default=5)
    parser.add_argument("--path", action="append", default=[], metavar="PROVIDER=DIR")
    parser.add_argument("--only", nargs="+", choices=CASES)
    args = parser.parse_args()
    if args.repeat < 2:
        parser.error("Use two or more measured pairs")
    args.paths = dict(s.split("=", 1) for s in args.path)
    check_fixtures(args.fixtures)
    results = []
    for task in args.only or CASES:
        for provider in CASES[task][-1]:
            with tempfile.TemporaryDirectory(dir=args.output.parent) as tmp:
                row = measure(args, task, provider, Path(tmp))
                results.append(row)
                args.output.write_text(json.dumps(results, indent=2, allow_nan=False))
                a, b = np.median(row["times_ns"], axis=1) / 1e6
                print(
                    task,
                    provider,
                    round(a, 3),
                    round(b, 3),
                    round(b / a, 3),
                    flush=True,
                )


if __name__ == "__main__":
    main()
