"""Write a self-contained summary and per-family raw measurements."""

import html
import json
from pathlib import Path
from statistics import median


def summarize(row, limit=None):
    if row["status"] != "passed":
        return {**row, "times": []}
    values = row["times"]
    mid = median(values)
    row["median_ns"] = mid
    row["mad_ns"] = median(abs(x - mid) for x in values)
    if row.get("baseline"):
        before = [s[row["clock"]] for s in row["baseline"]]
        if min(before) <= 0:
            raise ValueError("Nonpositive baseline duration")
        row["baseline_ns"] = median(before)
        ratios = [a / b for a, b in zip(values, before, strict=True)]
        row["change_pct"] = 100 * (median(ratios) - 1)
        row["regression"] = limit is not None and median(ratios) > 1 + limit / 100
        row["slower_pairs"] = sum(x > 1 for x in ratios)
    return row


def write(folder, rows, info):
    folder.mkdir(exist_ok=True, parents=True)
    payload = json.dumps({"info": info, "rows": rows}, indent=2)
    (folder / "results.json").write_text(payload + "\n")
    template = (Path(__file__).parents[1] / "templates/report.html").read_text()
    page = template.replace("{{title}}", html.escape(info["title"]))
    page = page.replace("{{data}}", payload.replace("<", r"\u003c"))
    (folder / "index.html").write_text(page)
