"""Compare two native Inference builds with disjoint eight-frame batches."""

import argparse
import hashlib
import io
import json
import struct
import subprocess
import tarfile
import tempfile
from pathlib import Path

import numpy as np
from onnx import TensorProto as T
from onnx import checker, numpy_helper, save
from onnx import helper as h
from PIL import Image

DIGEST = "64d0c4859f35a461889e0147755a999a48b49bf38a7e0f9bd27003f10db02fe5"
COUNT = 10240


def prepare(archive, root):
    with archive.open("rb") as source:
        if hashlib.file_digest(source, "sha256").hexdigest() != DIGEST:
            raise ValueError("Expected imagenette2-160.tgz")
    seen = set()
    with (
        tarfile.open(archive, "r|gz") as images,
        (root / "images.pack").open("wb") as target,
    ):
        for member in images:
            name = Path(member.name)
            if (
                not member.isfile()
                or name.suffix.lower() != ".jpeg"
                or name.name.startswith(".")
            ):
                continue
            raw = images.extractfile(member).read()
            digest = hashlib.sha256(raw).digest()
            if digest in seen:
                continue
            with Image.open(io.BytesIO(raw)) as im:
                if im.mode != "RGB" or im.format != "JPEG":
                    continue
            seen.add(digest)
            target.write(struct.pack("<I", len(raw)))
            target.write(raw)
            if len(seen) == COUNT:
                return
    raise ValueError("Insufficient unique RGB images")


def fixture(d):
    # Input bytes encode BGR minus 128. The graph emits one full-frame
    # rectangle whose score is the mean intensity divided by 256.
    nodes = [
        h.make_node("Cast", ["image"], ["real"], to=T.FLOAT),
        h.make_node("ReduceMean", ["real"], ["mean"], axes=[1, 2, 3], keepdims=0),
        h.make_node("Add", ["mean", "zero"], ["positive"]),
        h.make_node("Div", ["positive", "scale"], ["score"]),
        h.make_node("Reshape", ["score", "dims"], ["score3"]),
        h.make_node("Concat", ["bounds", "score3", "label"], ["rows"], axis=2),
    ]
    const = {
        "zero": np.float32(128),
        "scale": np.float32(256),
        "dims": np.array([8, 1, 1], np.int64),
        "bounds": np.tile(np.array([[[0, 0, 512, 320]]], np.float32), (8, 1, 1)),
        "label": np.zeros((8, 1, 1), np.float32),
    }
    graph = h.make_graph(
        nodes,
        "checked-mean",
        [h.make_tensor_value_info("image", T.INT8, [8, 3, 320, 512])],
        [h.make_tensor_value_info("rows", T.FLOAT, [8, 1, 6])],
        [numpy_helper.from_array(np.asarray(v), k) for k, v in const.items()],
    )
    model = h.make_model(graph, ir_version=8, opset_imports=[h.make_opsetid("", 17)])
    checker.check_model(model)
    save(model, d / "mean.onnx")


def read(root, name):
    samples = np.loadtxt(root / f"{name}.samples", dtype=np.int64)
    if samples.shape != (COUNT // 8, 4) or not np.array_equal(
        samples[:, 0], np.arange(8, COUNT + 1, 8)
    ):
        raise ValueError("Missing or repeated batch")
    scores = (root / f"{name}.scores").read_bytes()
    if len(scores) != COUNT * 8:
        raise ValueError("Missing scores")
    elapsed = float(samples[-1, 3]) / 1e6
    peak = int((root / f"{name}.rss").read_text().split()[0])
    return {
        "seconds": elapsed,
        "images_per_second": COUNT / elapsed,
        "peak_kib": peak,
        "p95_batch_ms": float(np.percentile(samples[:, 1] + samples[:, 2], 95)) / 1000,
        "score_sha256": hashlib.sha256(scores).hexdigest(),
        "batches_us": samples.tolist(),
    }


def report(root, output):
    results = {name: read(root, name) for name in ["after", "before"]}
    if results["before"]["score_sha256"] != results["after"]["score_sha256"]:
        raise ValueError("Different scores across builds")
    payload = json.dumps(
        {"images": COUNT, "archive_sha256": DIGEST, "results": results}, indent=2
    )
    output.mkdir(exist_ok=True, parents=True)
    (output / "results.json").write_text(payload, encoding="utf-8")
    page = (
        Path(__file__)
        .with_name("templates")
        .joinpath("report.html")
        .read_text(encoding="utf-8")
    )
    (output / "index.html").write_text(
        page.replace("{{data}}", payload), encoding="utf-8"
    )
    for name, row in results.items():
        print(
            name,
            round(row["images_per_second"], 2),
            "images/s",
            row["peak_kib"],
            "KiB peak RSS",
        )


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("archive", type=Path)
    parser.add_argument("before", type=Path)
    parser.add_argument("after", type=Path)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as temp:
        root = Path(temp)
        prepare(args.archive, root)
        fixture(root)
        for name in ("after", "before"):
            with (root / f"{name}.samples").open("w") as log:
                subprocess.run(
                    [
                        "/usr/bin/time",
                        "-o",
                        root / f"{name}.rss",
                        "-f",
                        "%M",
                        getattr(args, name).resolve(),
                        name,
                        str(1 << 28),
                        str(COUNT),
                    ],
                    stdout=log,
                    cwd=root,
                    check=True,
                )
        report(root, args.output)


if __name__ == "__main__":
    main()
