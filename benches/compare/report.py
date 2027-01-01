"""Validate complete comparison artifacts and write a local results page."""

import argparse
import json
from html import escape
from pathlib import Path

import numpy as np
from run import CASES


def read(path):
    return json.loads(path.read_text())


def checked(row):
    task = row["task"]
    _, _, _, _, tolerance, providers = CASES[task]
    times = np.asarray(row["times_ns"], dtype=float)
    if (
        row["provider"] not in providers
        or row["tolerance"] != tolerance
        or not 0 <= row["max_error"] <= tolerance
        or times.ndim != 2
        or times.shape[0] != 2
        or times.shape[1] < 2
        or not np.isfinite(times).all()
        or np.any(times <= 0)
    ):
        raise ValueError(f"Invalid paired evidence for {task}")
    return times / 1e6


def suite(rows):
    expected = {(task, p) for task, case in CASES.items() for p in case[-1]}
    for row in rows:
        task = row["task"]
        key = (task, row["provider"])
        if (
            key not in expected
            or row["units"] != CASES[task][1]
            or row["values"] != CASES[task][3]
        ):
            raise ValueError(f"Unexpected or repeated comparison {key}")
        expected.remove(key)
        checked(row)
    if expected:
        raise ValueError(f"Missing comparisons {sorted(expected)}")
    return rows


def stream(rows):
    cursor = 0
    totals = np.zeros((2, 2))
    for row in rows:
        count = min(64, 5000 - cursor)
        times = checked(row)
        if (
            row["task"] != "pipeline"
            or row["provider"] != "opencv_numpy"
            or row["first"] != cursor
            or count <= 0
            or row["units"] != count
            or row["values"] != count * 416 * 416 * 3
            or times.shape != (2, 2)
        ):
            raise ValueError("Missing, reordered or duplicated pipeline batch")
        totals += times
        cursor += count
    if cursor != 5000:
        raise ValueError("Incomplete COCO stream")
    return totals / 1000


def runtime(path, task):
    rows = np.loadtxt(path, dtype=np.int64, ndmin=2)
    count, batch, width = (5000, 1, 3549 * 85) if task == "detect" else (3925, 8, 1000)
    starts = np.arange(0, count, batch)
    if rows.shape != (len(starts), 6):
        raise ValueError(f"Incomplete runtime result in {path}")
    if (
        not np.array_equal(rows[:, 0], starts)
        or not np.array_equal(rows[:, 1], np.minimum(batch, count - starts))
        or np.any(rows[:, 2:4] <= 0)
        or np.any(rows[:, 4] != 0)
        or np.any(rows[:, 5] != width * rows[:, 1])
    ):
        raise ValueError(f"Runtime mismatch or invalid offsets in {path}")
    return rows[:, 2:4] / 1e6


def table(headers, rows):
    def cells(tag, values):
        return (
            "<tr>"
            + "".join(f"<{tag}>{escape(str(x))}</{tag}>" for x in values)
            + "</tr>"
        )

    return (
        "<section><table>"
        + cells("th", headers)
        + "".join(cells("td", r) for r in rows)
        + "</table></section>"
    )


def latency(v):
    m = np.median(v)
    return f"{m:.3f} ± {np.median(abs(v - m)):.3f}"


def comparisons(rows):
    for row in suite(rows):
        a, b = checked(row)
        rss = ["—" if x is None else f"{x / 2**20:.1f}" for x in row["peak_rss_bytes"]]
        yield [
            row["task"],
            row["provider"],
            f"{row['units']:,}",
            len(a),
            latency(a),
            latency(b),
            f"{np.median(b) / np.median(a):.3f}×",
            " / ".join(rss),
            f"{row['max_error']:.3g}",
        ]


def page(root):
    totals = stream(read(root / "volume.json"))
    mean = totals.mean(axis=1)
    body = [
        f"""<!doctype html><html lang="en"><meta charset="utf-8">
    <meta name="viewport" content="width=device-width,initial-scale=1">
    <title>DidPix | Paired comparisons</title>
    <style>body{{margin:auto;padding:4vw;max-width:1250px;font:16px/1.5 system-ui;background:#f5f8fa;color:#132f43}}
    h1{{font-size:clamp(30px,5vw,54px);letter-spacing:-.04em}}h2{{margin-top:2em}}p{{max-width:95ch}}a,b{{color:#00675d}}
    section{{background:white;overflow:auto;border-radius:12px}}table{{border-collapse:collapse;width:100%;font-size:14px;
    font-variant-numeric:tabular-nums}}td,th{{padding:10px;border-bottom:1px solid #dae6eb;text-align:left;white-space:nowrap}}
    th{{background:#193e54;color:white}}tr:hover{{background:#e5f4f1}}</style>
    <small>DIDPIX / NATIVE PERFORMANCE</small><h1>Paired comparisons</h1>
    <p><b>5,000 COCO images</b> · {mean[0]:.2f} s with DidPix and {mean[1]:.2f} s with OpenCV + NumPy per pass.
    The full stream produced {5000 * 416 * 416 * 3:,} checked float values per pass.</p>
    <p>PNG decode, horizontal flip and RGB float32 NCHW scaling. Each batch ran in both orders.
    Input encoding, disk reads, worker startup, result transfer and verification are outside the timers.
    Inputs are losslessly encoded 416 × 416 model frames. <a href="volume.json">Batch evidence</a></p>"""
    ]
    body.append(
        table(
            [
                "Order per batch",
                "DidPix s",
                "Reference s",
                "DidPix frames/s",
                "Reference frames/s",
            ],
            [
                [order, f"{a:.3f}", f"{b:.3f}", f"{5000 / a:.1f}", f"{5000 / b:.1f}"]
                for order, (a, b) in zip(
                    ["DidPix first", "Reference first"], totals.T, strict=True
                )
            ],
        )
    )
    body.append("""<h2>Operations</h2><p>Median ± median absolute deviation in milliseconds.
    The factor divides reference time by DidPix time. Below 1 means DidPix took longer.
    Linux peak RSS includes each entire worker and its imports. Each comparison used independent processes.
    <a href="final.json">Raw pairs</a></p>""")
    body.append(
        table(
            [
                "Task",
                "Reference",
                "Units",
                "Pairs",
                "DidPix ms",
                "Reference ms",
                "Factor",
                "Peak MiB D / R",
                "Max error",
            ],
            comparisons(read(root / "final.json")),
        )
    )
    body.append("""<p>COCO indexing compares counts by image. Datumaro also constructs annotation objects.
    Duplicate keys are synthetic with multiplicity at most two. Conflicts count earlier same-class boxes
    with IoU above 0.9 per image. The dense IoU matrix uses normalized coordinates independent of image ID.
    The C++ flip control uses the same OpenCV library as the native implementation.</p>
    <h2>Prepared ONNX sessions</h2><p>Each row covers one full pass. Host inputs and destinations are
    prepared before dispatch. The hybrid provider allows CPU fallback. P95 is per call.
    Loading, warmup and output comparison are excluded.</p>""")
    detail = []
    for task in ("classify", "detect"):
        for backend in ("cpu", "hybrid"):
            x = runtime(root / f"{task}-{backend}.txt", task)
            a, b = x.sum(axis=0) / 1000
            p, q = np.percentile(x, 95, axis=0)
            detail.append(
                [
                    task,
                    backend,
                    len(x),
                    f"{a:.3f}",
                    f"{b:.3f}",
                    f"{p:.2f}",
                    f"{q:.2f}",
                    f"{(a / b - 1) * 100:+.2f}%",
                ]
            )
    body.append(
        table(
            [
                "Task",
                "Provider",
                "Calls",
                "DidPix s",
                "ORT s",
                "DidPix P95 ms",
                "ORT P95 ms",
                "Time delta",
            ],
            detail,
        )
    )
    auto = read(root / "autolabel.json")
    results = auto["results"]
    if (
        set(results) != {"DidPix", "Vote", "OpenCV", "Ultralytics"}
        or auto["images"] != 3983
        or auto["iou"] != 0.65
        or auto["cap"] != 100
    ):
        raise ValueError("Incomplete or incompatible detection protocol")
    body.append(f"""<h2>AutoLabel accuracy</h2><p>{auto["candidates"]:,} frozen candidates on 3,983 COCO images
    outside calibration. The same model produced all inputs. NMS IoU 0.65, maximum 100 proposals.
    Vote changes coordinates after selection. Client times include different adapters and cannot rank kernels.
    <a href="autolabel.json">Per-class results</a></p>""")
    body.append(
        table(
            ["Policy", "AP", "AP50", "AP75", "Small", "Medium", "Large", "Proposals"],
            [
                [
                    name,
                    *[
                        f"{100 * v[key]:.3f}"
                        for key in ("AP", "AP50", "AP75", "small", "medium", "large")
                    ],
                    v["proposals"],
                ]
                for name, v in results.items()
            ],
        )
    )
    return "\n".join(body) + "</html>"


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("results", type=Path)
    root = parser.parse_args().results
    (root / "index.html").write_text(page(root))
