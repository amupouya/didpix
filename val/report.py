"""Generate a self-contained quality report from one complete suite."""

from html import escape
from pathlib import Path
from string import Template


def number(value):
    return f"{value:,}" if isinstance(value, int) else f"{100 * value:.3f}"


def task_table(name, task):
    results = task["results"]
    fields = [
        k
        for k, v in next(iter(results.values())).items()
        if isinstance(v, (float, int))
    ]
    key = task["metric"]
    head = "".join(f"<th>{escape(k)}</th>" for k in fields)
    rows = []
    for policy, scores in results.items():
        cells = "".join(f"<td>{number(scores[k])}</td>" for k in fields)
        rows.append(f"<tr><th>{escape(policy)}</th>{cells}</tr>")
    slices = ""
    comparison = ""
    if "comparison" in task:
        candidate, baseline = task["comparison"]
        delta = 100 * (results[candidate][key] - results[baseline][key])
        comparison = (
            f"<b>{escape(candidate)} − {escape(baseline)} · {delta:+.3f} points</b>"
        )

    if "by_class" in next(iter(results.values())):
        labels = next(iter(results.values()))["by_class"]
        policies = list(results)

        details = []
        for label in labels:
            values = [results[k]["by_class"][label] for k in policies]
            diff = values[policies.index(candidate)] - values[policies.index(baseline)]
            cols = "".join(f"<td>{number(v)}</td>" for v in values)
            details.append(
                (
                    diff,
                    f"<tr><th>{escape(label)}</th>{cols}<td>{100 * diff:+.3f}</td></tr>",
                )
            )
        down = sum(d < 0 for d, _ in details)
        up = sum(d > 0 for d, _ in details)
        slices = (
            f"<details><summary>Per class · {down} lower, {up} higher, {len(details) - down - up} unchanged</summary><div><table><tr><th>Class</th>"
            + "".join(f"<th>{escape(x)}</th>" for x in policies)
            + f"<th>{escape(candidate)} − {escape(baseline)}</th></tr>"
            + "".join(html for _, html in sorted(details))
            + "</table></div></details>"
        )
    settings = " · ".join(f"{escape(k)} {v:.5g}" for k, v in task["settings"].items())
    return f"""<section><h2>{escape(name.title())} / {escape(key)}</h2>
    {comparison}
    <p>{escape(task.get("description", ""))}</p>
    <p>{task["calibration"]:,} fit or calibration samples · {task["evaluation"]:,} evaluation samples</p>
    <div><table><thead><tr><th>Method</th>{head}</tr></thead><tbody>{"".join(rows)}</tbody></table></div>
    <p>{settings}</p>{slices}</section>"""


def render(data, path):
    template = Template(Path(__file__).with_name("report.html").read_text())
    content = template.substitute(
        app=escape(data["app"].title()),
        platform=escape(f"OpenCV {data['opencv']} · {data['provider']}"),
        sections="".join(task_table(k, t) for k, t in data["tasks"].items()),
        notes="".join(f"<li>{escape(note)}</li>" for note in data["limitations"]),
        digest=escape(data["evidence"]),
    )
    path.write_text(content, encoding="utf-8")
