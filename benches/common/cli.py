"""Validate the run configuration and discover enabled targets."""

import argparse
import re
from pathlib import Path


def parse(description):
    parser = argparse.ArgumentParser(description=description)
    parser.add_argument("build", type=Path)
    parser.add_argument("--scenarios", action="store_true")
    parser.add_argument("--config", default="Release")
    parser.add_argument(
        "--only", default=".*", help="Regular expression on target names"
    )
    parser.add_argument("--file", help="Scenario source name, e.g. batch.cpp")
    parser.add_argument(
        "--baseline", type=Path, help="Directory containing prior bench executables"
    )
    parser.add_argument(
        "--max-regression",
        type=float,
        help="Fail a paired comparison above this percentage",
    )
    parser.add_argument("--repeat", type=int, default=7)
    parser.add_argument("--seconds", type=float, default=0.03)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    if args.repeat < 1 or not 0 < args.seconds <= 60:
        parser.error(
            "Expected positive repetitions and a duration of at most 60 seconds"
        )
    if args.max_regression is not None and (
        not args.baseline or not 0 <= args.max_regression < float("inf")
    ):
        parser.error(
            "--max-regression requires a baseline and a finite nonnegative percentage"
        )
    if args.file and not args.scenarios:
        parser.error("--file requires --scenarios")
    if args.scenarios and args.baseline:
        parser.error("Compare isolated kernels only")
    group = "scenarios" if args.scenarios else "kernels"
    location = args.build.resolve() / "benches"
    manifest = location / f"{group}-{args.config}.txt"
    if not manifest.is_file():
        parser.error(
            f"Missing {manifest}. Enable benchmarks and select the correct configuration"
        )
    targets = [
        Path(s)
        for s in manifest.read_text().splitlines()
        if re.search(args.only, Path(s).name)
    ]
    if not targets:
        parser.error("No matching targets")
    return args, targets, group
