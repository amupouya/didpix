"""Run one workload family or every configured target, sequentially."""

import platform
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

from common.cli import parse
from common.report import summarize, write
from common.run import compare, scenarios


def collect(args, target):
    try:
        rows = list(
            scenarios(target, args.repeat)
            if args.scenarios
            else compare(
                target,
                args.repeat,
                args.seconds,
                args.baseline.resolve() if args.baseline else None,
            )
        )
    except (
        OSError,
        ValueError,
        KeyError,
        RuntimeError,
        subprocess.TimeoutExpired,
    ) as exc:
        rows = [
            {"file": target.name, "name": str(exc), "status": "failed", "times": []}
        ]
        print(target.name, exc, file=sys.stderr)
    if args.file:
        rows = [
            r
            for r in rows
            if Path(r["file"]).name == args.file or r["status"] == "failed"
        ]
    return [summarize(row, args.max_regression) for row in rows]


def main():
    if sys.argv[1:2] == ["coverage"]:
        from common.inventory import main as coverage

        return coverage(sys.argv[2:])
    args, targets, group = parse(__doc__)
    output = args.output or args.build / "results" / group
    info = {
        "title": f"DidPix · {group} · {args.config}",
        "system": platform.platform(),
        "repeats": args.repeat,
        "clock": "wall" if args.scenarios else "CPU unless marked wall",
        "max_regression": args.max_regression,
        "baseline": str(args.baseline) if args.baseline else None,
    }
    all_rows = []
    for target in targets:
        rows = collect(args, target)
        if not rows:
            continue
        write(output / target.name, rows, info)
        all_rows.extend(rows)
    if not all_rows:
        raise SystemExit("No cases matched")
    sources = defaultdict(list)
    for row in all_rows:
        if row["file"].endswith(".cpp"):
            sources[row["file"]].append(row)
    for file, cases in sources.items():
        write(output / "files" / Path(file).with_suffix(""), cases, info)
    write(output, all_rows, info)
    failed = sum(r["status"] != "passed" for r in all_rows)
    regressions = sum(bool(row.get("regression")) for row in all_rows)
    print(
        f"{len(targets)} targets, {len(all_rows)} cases, {failed} failed or skipped, {regressions} above budget"
    )
    print((output / "index.html").resolve())
    return int(bool(failed or regressions))


if __name__ == "__main__":
    sys.exit(main())
