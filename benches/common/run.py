"""Collect isolated samples without importing the native library into Python."""

import json
import os
import re
import subprocess
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def invoke(command, **env):
    result = subprocess.run(
        command,
        check=False,
        text=True,
        capture_output=True,
        env={**os.environ, **env},
        timeout=600,
    )
    if result.returncode and not (
        result.returncode == 1
        and "DIDPIX_SAMPLE\t" in result.stdout
        and "\tfailed" in result.stdout
    ):
        raise RuntimeError(
            (result.stderr + result.stdout)[-1500:] or f"exit {result.returncode}"
        )
    return result.stdout


def scenarios(executable, repeats):
    text = invoke(
        [executable, f"--gtest_repeat={repeats + 1}", "--gtest_color=no"],
        DIDPIX_SCENARIOS="1",
    )
    rows = defaultdict(list)
    for line in text.splitlines():
        if line.startswith("DIDPIX_SAMPLE\t"):
            _, file, name, ns, status = line.split("\t")
            path = Path(file).resolve().relative_to(ROOT)
            rows[path.as_posix(), name].append((int(ns), status))
    if not rows:
        raise ValueError("No instrumented tests reported")
    for (file, name), samples in rows.items():
        if len(samples) != repeats + 1:
            raise ValueError(f"Incomplete scenario {name}")
        # Drop the warmup time, but never drop a failed or skipped warmup.
        status = next((s for _, s in samples if s != "passed"), "passed")
        yield {
            "file": file,
            "name": name,
            "status": status,
            "times": [ns for ns, _ in samples[1:]],
        }


def kernels(executable, seconds):
    text = invoke(
        [executable, "--benchmark_format=json", f"--benchmark_min_time={seconds}s"]
    )
    rows = {}
    for case in json.loads(text)["benchmarks"]:
        if case.get("error_occurred") or case.get("skipped"):
            raise ValueError(f"{case['name']}: {case.get('error_message', 'skipped')}")
        name = case["name"]
        if name in rows:
            raise ValueError(f"Duplicate benchmark name {name}")
        # Earlier baselines did not label kernel sources. Never turn arbitrary
        # labels into output paths, even when comparing a local binary.
        source = case.get("label")
        if source is not None:
            match = re.fullmatch(
                r"(modules|apps)/([a-z0-9_]+)/benches/[a-z0-9_]+[.]cpp", source
            )
            if not match or executable.name.removesuffix(".exe") != "bench." + ".".join(
                match.groups()
            ):
                raise ValueError(f"Unexpected benchmark source {source}")
        factor = {"ns": 1, "us": 1e3, "ms": 1e6, "s": 1e9}[case["time_unit"]]
        if case["cpu_time"] <= 0 or case["real_time"] <= 0:
            raise ValueError(f"Nonpositive run time for {case['name']}")
        rows[name] = {
            "source": source,
            "cpu": case["cpu_time"] * factor,
            "wall": case["real_time"] * factor,
            "iterations": case["iterations"],
            "rate": case["items_per_second"],
        }
    if not rows:
        raise ValueError("No benchmark cases")
    return rows


def compare(executable, repeats, seconds, baseline):
    pair = [executable]
    if baseline:
        pair.append(baseline / executable.name)
    samples = {path: defaultdict(list) for path in pair}
    if len(samples) != len(pair):
        raise ValueError("The baseline must be a different build")
    names = None
    for _ in range(repeats):
        for path in pair:
            measured = kernels(path, seconds)
            if names is not None and names != measured.keys():
                raise ValueError("Case lists differ between runs")
            names = measured.keys()
            for name, result in measured.items():
                samples[path][name].append(result)
        pair.reverse()
    for name, current in samples[executable].items():
        before = samples[baseline / executable.name][name] if baseline else []
        sources = {sample.get("source") for sample in current}
        if len(sources) != 1:
            raise ValueError(f"Inconsistent source for {name}")
        clock = "wall" if "/real_time" in name else "cpu"
        yield {
            "clock": clock,
            "file": current[0].get("source") or executable.name.removesuffix(".exe"),
            "name": name,
            "status": "passed",
            "times": [s[clock] for s in current],
            "current": current,
            "baseline": before,
        }
