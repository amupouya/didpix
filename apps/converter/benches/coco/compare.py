"""Compare COCO detection export on disk, checking every row after every run."""

import argparse
import hashlib
import itertools
import json
import os
import subprocess
import sys
import tempfile
from html import escape
from importlib.metadata import version
from pathlib import Path
from statistics import median
from string import Template

from dataset import DIGEST, prepare, verify


def measure(command, root):
    memory = root / "peak.txt"
    run = subprocess.run(
        ["/usr/bin/time", "-o", memory, "-f", "%M", *command],
        capture_output=True,
        text=True,
        timeout=600,
        check=False,
        env={
            **os.environ,
            "YOLO_OFFLINE": "true",
            "OMP_NUM_THREADS": "1",
            "OPENBLAS_NUM_THREADS": "1",
        },
    )
    if run.returncode:
        raise RuntimeError(run.stderr[-1600:])
    ns = int(run.stdout.strip().splitlines()[-1])
    if ns <= 0:
        raise ValueError("Invalid elapsed time")
    return {"ns": ns, "peak_kib": int(memory.read_text().strip())}


def sample(name, binaries, data, expected, base):
    with tempfile.TemporaryDirectory(dir=base) as temp:
        root = Path(temp)
        dest = root / "output"
        if name == "Ultralytics":
            command = [
                sys.executable,
                Path(__file__).with_name("ultralytics_run.py"),
                data.parent,
                dest,
            ]
            labels = dest / "labels" / "val2017"
        else:
            command = [binaries[name], data, dest]
            labels = dest
        result = measure(command, root)
        result["max_error_px"] = verify(labels, expected)
        return result


def report(result, output):
    medians = result["medians"]
    longest = max(row["ns"] for row in medians.values())
    summary = []
    for name, row in medians.items():
        worst = max(sample["max_error_px"] for sample in result["samples"][name])
        summary.append(
            f"<tr><td>{name}</td><td>{row['ns'] / 1e6:,.2f}</td>"
            f'<td><meter value="{row["ns"]}" max="{longest}"></meter></td>'
            f"<td>{row['peak_kib'] / 1024:.2f}</td><td>{worst:.5g}</td></tr>"
        )
    runs = []
    for i, order in enumerate(result["orders"]):
        cells = "".join(
            f"<td>{result['samples'][name][i]['ns'] / 1e6:,.2f} ms</td>"
            for name in medians
        )
        runs.append(f"<tr><td>{' → '.join(order)}</td>{cells}</tr>")
    template = Path(__file__).with_name("templates") / "report.html"
    page = Template(template.read_text(encoding="utf-8")).substitute(
        images=f"{result['images']:,}",
        boxes=f"{result['boxes']:,}",
        size=f"{result['bytes']:,}",
        summary="".join(summary),
        head="".join(f"<th>{name}</th>" for name in medians),
        runs="".join(runs),
        version=escape(result["ultralytics"]),
    )
    (output / "index.html").write_text(page, encoding="utf-8")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("input", type=Path)
    parser.add_argument("binary", type=Path)
    parser.add_argument("--before", type=Path)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    args.output.mkdir(parents=True, exist_ok=True)
    binaries = {"DidPix": args.binary.resolve()}
    if args.before:
        binaries["Previous"] = args.before.resolve()
    names = [*binaries, "Ultralytics"]
    # Every implementation occupies every position equally often.
    orders = list(itertools.permutations(names))
    if len(orders) == 2:
        orders *= 3
    result = {
        "input_sha256": DIGEST,
        "ultralytics": version("ultralytics"),
        "executables": {
            k: hashlib.sha256(v.read_bytes()).hexdigest() for k, v in binaries.items()
        },
        "orders": orders,
        "samples": {k: [] for k in names},
    }
    with tempfile.TemporaryDirectory(dir=args.output) as temp:
        root = Path(temp)
        source = root / "input"
        source.mkdir()
        data = source / "instances_val2017.json"
        expected = prepare(args.input, data)
        result["images"] = len(expected)
        result["boxes"] = sum(map(len, expected.values()))
        result["bytes"] = data.stat().st_size
        for order in orders:
            for name in order:
                row = sample(name, binaries, data, expected, root)
                print(name, row, flush=True)
                result["samples"][name].append(row)
    result["medians"] = {
        name: {k: median(r[k] for r in rows) for k in ("ns", "peak_kib")}
        for name, rows in result["samples"].items()
    }
    (args.output / "results.json").write_text(
        json.dumps(result, indent=2), encoding="utf-8"
    )
    report(result, args.output)
    print(result["medians"])
    return int(
        result["medians"]["DidPix"]["ns"] >= result["medians"]["Ultralytics"]["ns"]
    )


if __name__ == "__main__":
    sys.exit(main())
