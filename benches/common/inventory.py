"""Join measured CPU and device reports against the native source tree."""

import argparse
import html
import json
import os
from collections import defaultdict
from pathlib import Path
from urllib.parse import quote

from .run import ROOT


def inventory(root, reports):
    sources = {}
    for group in ("apps", "modules"):
        for path in sorted((root / group).glob("*/tests/*.cpp")):
            test = path.relative_to(root)
            bench = test.parents[1] / "benches" / path.name
            sources[test] = bench
    if not sources:
        raise ValueError("No native test files found")

    cases = defaultdict(list)
    known = set(sources) | set(sources.values())
    for directory in reports:
        rows = json.loads((directory / "results.json").read_text())["rows"]
        if not rows:
            raise ValueError(f"No measurements in {directory}")
        for row in rows:
            path = Path(row["file"])
            if path not in known or not (root / path).is_file():
                raise ValueError(
                    f"Unknown or unattributed measurement in {directory}: {path}"
                )
            cases[path].append(row)

    def status(path):
        if not (root / path).is_file():
            return "missing"
        if path not in cases:
            return "unmeasured"
        if any(r["status"] != "passed" or not r["times"] for r in cases[path]):
            return "failed"
        if any(r.get("regression") for r in cases[path]):
            return "over budget"
        return "passed"

    return [
        {
            "domain": test.parents[1].as_posix(),
            "file": test.name,
            "scenario": status(test),
            "kernel": status(bench),
        }
        for test, bench in sources.items()
    ]


def write_inventory(output, rows, reports):
    output.mkdir(parents=True, exist_ok=True)
    (output / "coverage.json").write_text(json.dumps(rows, indent=2) + "\n")
    groups = defaultdict(list)
    for row in rows:
        groups[row["domain"]].append(row)
    blocks = []
    for domain, group in groups.items():
        passed = sum(r["kernel"] == "passed" for r in group)
        body = "".join(
            f"<tr><td>{html.escape(r['file'])}</td>"
            + "".join(
                f'<td data-state="{r[k]}">{r[k]}</td>' for k in ("scenario", "kernel")
            )
            + "</tr>"
            for r in group
        )
        blocks.append(
            f"<details><summary>{html.escape(domain)} · {passed}/{len(group)} kernels</summary>"
            f"<table><tr><th>File</th><th>Scenario</th><th>Kernel</th></tr>{body}</table></details>"
        )
    links = []
    for directory in reports:
        path = os.path.relpath(directory / "index.html", output)
        links.append(
            f'<a href="{quote(Path(path).as_posix())}">{html.escape(directory.name)}</a>'
        )
    template = (Path(__file__).parents[1] / "templates/coverage.html").read_text()
    summary = " · ".join(
        f"{sum(r[k] == 'passed' for r in rows)}/{len(rows)} {k} files"
        for k in ("scenario", "kernel")
    )
    page = template.replace("{{summary}}", summary).replace(
        "{{links}}", " · ".join(links)
    )
    (output / "index.html").write_text(page.replace("{{domains}}", "".join(blocks)))
    print(summary)
    print((output / "index.html").resolve())


def main(argv):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("reports", nargs="+", type=Path)
    parser.add_argument("--output", required=True, type=Path)
    args = parser.parse_args(argv)
    if args.output.resolve() in {d.resolve() for d in args.reports}:
        parser.error("Use a separate output directory to preserve the input reports")
    try:
        rows = inventory(ROOT, args.reports)
        write_inventory(args.output, rows, args.reports)
    except (OSError, ValueError, KeyError) as error:
        parser.error(str(error))
    return int(any(r[k] != "passed" for r in rows for k in ("scenario", "kernel")))
