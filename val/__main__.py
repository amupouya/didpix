"""Run an opt-in validation suite against local assets."""

import argparse
import importlib
import sys
from pathlib import Path

from common import digest, save


def main():
    root = Path(__file__).resolve().parents[1]
    suites = {
        p.parents[1].name: p.parent for p in (root / "apps").glob("*/val/suite.py")
    }
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("app", choices=sorted(suites))
    parser.add_argument("--build", type=Path, default=root / "build/release")
    parser.add_argument("--inputs", type=Path, default=root / "build/val/inputs")
    parser.add_argument("--output", type=Path, default=root / "build/val")
    parser.add_argument(
        "--collect",
        action="store_true",
        help="Run the original ONNX models before scoring",
    )
    parser.add_argument(
        "--cuda",
        action="store_true",
        help="Request the CUDA provider during collection",
    )
    parser.add_argument(
        "--holdout",
        action="store_true",
        help="Use the app's separate frozen evaluation suite",
    )
    args = parser.parse_args()
    if args.cuda and not args.collect:
        parser.error("--cuda requires --collect")
    sys.path.insert(0, str(suites[args.app]))
    if args.holdout and not (suites[args.app] / "holdout.py").is_file():
        parser.error("No holdout suite for this app")
    suite = importlib.import_module("holdout" if args.holdout else "suite")
    driver = (
        args.build
        / "val"
        / ("val_" + args.app + (".exe" if sys.platform == "win32" else ""))
    )
    if not driver.is_file():
        parser.error(f"Missing {driver}. Build with DIDPIX_BUILD_VAL=ON.")
    out = args.output / args.app
    if args.holdout:
        out = out / "holdout"
    out.mkdir(parents=True, exist_ok=True)
    if args.collect:
        suite.collect(args.inputs, out, args.cuda)
    data = suite.evaluate(driver, args.inputs, out)
    data.update(
        app=args.app + (" holdout" if args.holdout else ""),
        driver=digest(driver),
        evidence=digest(out / "evidence.json"),
    )
    save(out / "results.json", data)
    from report import render

    render(data, out / "report.html")
    print(out / "report.html")


if __name__ == "__main__":
    main()
