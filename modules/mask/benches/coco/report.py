"""Summarize paired executions of the checked COCO mask driver."""

import argparse
import json
from pathlib import Path
from statistics import median
from string import Template

MASKS = 36_781
PIXELS = 10_114_604_188


def load(path):
    rows = [list(map(int, row.split())) for row in path.read_text().splitlines()]
    expected = [*range(32, MASKS, 32), MASKS]
    if len(rows) != len(expected):
        raise ValueError(f"Incomplete run in {path}")
    for end, row in zip(expected, rows, strict=True):
        if len(row) != 4 or row[0] != end or min(row[1:]) <= 0:
            raise ValueError(f"Invalid record at {end} in {path}")
    if sum(row[1] for row in rows) != PIXELS:
        raise ValueError(f"Unexpected pixel count in {path}")
    return rows


def summarize(pairs, output):
    batches = []
    sizes = None
    samples = {
        "Previous": [],
        "OpenCV with previous": [],
        "DidPix": [],
        "OpenCV with DidPix": [],
    }
    for previous, current in pairs:
        old, new = load(previous), load(current)
        if sizes is None:
            sizes = [r[:2] for r in old]
        if any([r[:2] for r in run] != sizes for run in (old, new)):
            raise ValueError("Runs do not cover the same batches")
        batches.append({"previous": old, "current": new})
        for series, (run, column) in zip(
            samples.values(), [(old, 2), (old, 3), (new, 2), (new, 3)], strict=True
        ):
            series.append(sum(row[column] for row in run) / 1e9)

    times = {key: median(series) for key, series in samples.items()}
    result = {
        "masks": MASKS,
        "pixels": PIXELS,
        "seconds": samples,
        "median_seconds": times,
        "columns": ["masks_completed", "batch_pixels", "didpix_ns", "opencv_ns"],
        "batches": batches,
    }
    output.mkdir(parents=True, exist_ok=True)
    (output / "results.json").write_text(json.dumps(result, indent=2) + "\n")
    chart = []
    for name, value in times.items():
        measurements = " · ".join(f"{n:.3f}" for n in samples[name])
        chart.append(
            f'<tr><th>{name}</th><td>{measurements}</td><td><meter max="{max(times.values())}" value="{value}"></meter> {value:.3f}</td></tr>'
        )
    page = Template(
        Path(__file__).with_name("templates").joinpath("report.html").read_text()
    )
    (output / "index.html").write_text(
        page.substitute(
            rows="\n".join(chart),
            pairs=len(pairs),
            prior=f"{times['Previous'] / times['DidPix']:.2f}",
            peer=f"{times['OpenCV with DidPix'] / times['DidPix']:.2f}",
        )
    )
    print(json.dumps(samples))
    return times["DidPix"] < min(times["Previous"], times["OpenCV with DidPix"])


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--pair",
        type=Path,
        nargs=2,
        metavar=("BEFORE", "AFTER"),
        action="append",
        required=True,
    )
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    raise SystemExit(0 if summarize(args.pair, args.output) else 1)
