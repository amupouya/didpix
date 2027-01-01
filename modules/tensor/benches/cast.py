"""Compare the checked C++ frame benchmark with a prepared NumPy destination."""

import argparse
import json
import math
import platform
import subprocess
from pathlib import Path
from statistics import median
from time import perf_counter_ns

import numpy as np


def native(binary, shape):
    name = "CastFrame/" + "/".join(map(str, shape)) + "/real_time"
    command = [
        binary,
        f"--benchmark_filter=^{name}$",
        "--benchmark_format=json",
        "--benchmark_min_time=0.08s",
    ]
    run = subprocess.run(command, check=True, capture_output=True, timeout=90)
    (row,) = json.loads(run.stdout)["benchmarks"]
    if row.get("error_occurred") or row.get("skipped") or row["name"] != name:
        raise ValueError(f"Invalid result from {binary}: {row}")
    scale = {"ns": 1, "us": 1e3, "ms": 1e6, "s": 1e9}[row["time_unit"]]
    return row["real_time"] * scale


def reference(shape):
    rows, width, padding = shape
    pitch = width * 3 + padding
    storage = np.arange(rows * pitch, dtype=np.uint8).reshape(rows, pitch)
    src = storage[:, : width * 3].reshape(rows, width, 3)
    dst = np.empty(src.shape, dtype=np.float32)
    np.copyto(dst, src)
    start = perf_counter_ns()
    count = 0
    while True:
        np.copyto(dst, src)
        count += 1
        elapsed = perf_counter_ns() - start
        if elapsed >= 80_000_000:
            break
    if not np.array_equal(src, dst):
        raise ValueError("Incorrect NumPy conversion")
    return elapsed / count


def compare(paths, shape, repeats):
    # Rotate the first participant and reverse order to distribute drift.
    names = [*paths, "numpy"]
    samples = {name: [] for name in names}
    for i in range(repeats):
        order = names if i % 2 == 0 else names[::-1]
        for name in order:
            value = reference(shape) if name == "numpy" else native(paths[name], shape)
            if not math.isfinite(value) or value <= 0:
                raise ValueError(f"Invalid elapsed time for {name}")
            samples[name].append(value)
        if i % 2:
            names = names[1:] + names[:1]
    return {
        "shape": shape,
        "wall_ns": samples,
        "median_ns": {name: median(values) for name, values in samples.items()},
        "paired_time_ratio": {
            name: median(a / b for a, b in zip(samples["current"], values, strict=True))
            for name, values in samples.items()
            if name != "current"
        },
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("binary", type=Path)
    parser.add_argument(
        "--baseline", type=Path, help="Previous SDK with the same CastFrame cases"
    )
    parser.add_argument("--repeat", type=int, default=12)
    args = parser.parse_args()
    if args.repeat < 2:
        parser.error("Use at least two trials")
    paths = {"current": args.binary.resolve(strict=True)}
    if args.baseline:
        paths["baseline"] = args.baseline.resolve(strict=True)
        if paths["current"].samefile(paths["baseline"]):
            parser.error("The baseline must be a separate executable")
    report = {
        "platform": platform.platform(),
        "numpy": np.__version__,
        "shape_fields": ["rows", "width", "row_padding_bytes"],
        "cases": [
            compare(paths, shape, args.repeat)
            for shape in ((1080, 1920, 0), (2160, 3840, 0), (2160, 3840, 64))
        ],
    }
    print(json.dumps(report, indent=2))


if __name__ == "__main__":
    main()
