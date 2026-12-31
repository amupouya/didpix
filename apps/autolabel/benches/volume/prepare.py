"""Fit a small RGB classifier and export an independent held-out score reference."""

import argparse
import tarfile
from pathlib import Path

import numpy as np
import onnx
from onnx import TensorProto, helper, numpy_helper
from PIL import Image


def read(archive):
    """Use archive order and read members directly without extracting paths."""
    records = {"train": [], "val": []}
    with tarfile.open(archive, "r|gz") as source:
        for member in source:
            path = Path(member.name)
            if not member.isfile() or path.suffix != ".JPEG" or len(path.parts) != 4:
                continue
            _, split, label, _ = path.parts
            if split not in records:
                continue
            with Image.open(source.extractfile(member)) as image:
                thumb = image.convert("RGB").resize((8, 8), Image.Resampling.BOX)
            records[split].append((label, np.asarray(thumb)))
    return records


def matrix(images):
    return images.reshape(len(images), 192).astype("float32") / 256


def export(weights, bias, target):
    nodes = [
        helper.make_node("Flatten", ["in"], ["flat"]),
        helper.make_node("Gemm", ["flat", "weight", "bias"], ["out"]),
    ]
    graph = helper.make_graph(
        nodes,
        "held_out",
        [helper.make_tensor_value_info("in", TensorProto.FLOAT, [8, 8, 8, 3])],
        [helper.make_tensor_value_info("out", TensorProto.FLOAT, [8, 10])],
        [
            numpy_helper.from_array(weights, "weight"),
            numpy_helper.from_array(bias, "bias"),
        ],
    )
    model = helper.make_model(
        graph, opset_imports=[helper.make_opsetid("", 17)], ir_version=9
    )
    onnx.checker.check_model(model)
    onnx.save(model, target / "trained.onnx")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("archive", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    records = read(args.archive)
    classes = sorted({row[0] for row in records["train"]})
    if len(classes) != 10 or len(records["val"]) < 3920:
        parser.error(
            "Expected the ten-class Imagenette archive with its validation split"
        )
    # Use a fixed workload of 490 complete batches. No held-out rows enter the fit.
    train = matrix(np.stack([row[1] for row in records["train"]]))
    y = np.array([classes.index(row[0]) for row in records["train"]])
    mean = train.mean(axis=0)
    train -= mean
    weights = np.linalg.solve(
        train.T @ train + np.eye(192) * 2, train.T @ np.eye(10)[y]
    ).astype("float32")
    bias = (-mean @ weights).astype("float32")
    images = np.stack([row[1] for row in records["val"][:3920]])
    scores = matrix(images) @ weights + bias
    args.output.mkdir(parents=True, exist_ok=False)
    images.tofile(args.output / "val.rgb")
    scores.tofile(args.output / "val.scores")
    export(weights, bias, args.output)
    print(f"Trained on {len(y)} images, prepared {len(images)} validation images")


if __name__ == "__main__":
    main()
