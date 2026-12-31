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
        "--native",
        choices=("cpu", "hybrid", "replay"),
        help="Check direct native inference and association on extended evidence",
    )
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument(
        "--extended",
        dest="variant",
        action="store_const",
        const="extended",
        help="Run the optional external checks",
    )
    mode.add_argument(
        "--holdout",
        dest="variant",
        action="store_const",
        const="holdout",
        help="Use the app's separate frozen evaluation suite",
    )
    args = parser.parse_args()
    if args.cuda and not args.collect:
        parser.error("--cuda requires --collect")
    sys.path.insert(0, str(suites[args.app]))
    variant = args.variant or ""
    if variant == "extended":
        sys.path.insert(0, str(suites[args.app] / "extended"))
    if args.native and (variant != "extended" or args.collect):
        parser.error("--native requires existing --extended evidence without --collect")
    module = "holdout" if variant == "holdout" else "suite"
    if not (Path(sys.path[0]) / (module + ".py")).is_file():
        parser.error(f"No {variant} suite for this app")
    suite = importlib.import_module(module)
    driver = (
        args.build
        / "val"
        / ("val_" + args.app + (".exe" if sys.platform == "win32" else ""))
    )
    if not driver.is_file():
        parser.error(f"Missing {driver}. Build with DIDPIX_BUILD_VAL=ON.")
    if (
        variant == "extended"
        and not driver.with_stem(driver.stem + "_extended").is_file()
    ):
        parser.error(f"Build {driver.stem}_extended with local ONNX Runtime enabled")
    out = args.output / args.app
    if variant:
        out = out / variant
    out.mkdir(parents=True, exist_ok=True)
    if args.collect:
        suite.collect(args.inputs, out, args.cuda)
    data = suite.evaluate(driver, args.inputs, out)
    if args.native:
        suite.native(driver, args.inputs, out, args.native, data)
    data.update(
        app=f"{args.app} {variant}".rstrip(),
        driver=digest(driver),
        evidence=digest(out / "evidence.json"),
    )
    if args.native:
        out = out / "native"
        out.mkdir(exist_ok=True)
    save(out / "results.json", data)
    from report import render

    render(data, out / "report.html")
    print(out / "report.html")


if __name__ == "__main__":
    main()
