"""AutoLabel validation. One frozen model output per sample, shared across policies."""

import json
from pathlib import Path

import classify
import cv2
import detect
import numpy as np
import onnxruntime as ort
import segment
from common import digest, save

FILES = ("detect", "segment", "classify", "fit")
HERE = Path(__file__).parent


def inputs_at(folder, manifest="inputs.sha256"):
    inputs = {}
    for line in (HERE / manifest).read_text().splitlines():
        expected, name = line.split()
        if digest(folder / name) != expected:
            raise ValueError(f"Input checksum mismatch: {name}")
        inputs[name] = expected
    return inputs


def runtime(inputs, cuda):
    provider = "CUDAExecutionProvider" if cuda else "CPUExecutionProvider"
    opts = ort.SessionOptions()
    opts.intra_op_num_threads = opts.inter_op_num_threads = 1

    def load(name):
        net = ort.InferenceSession(str(inputs / name), opts, providers=[provider])
        if net.get_providers()[0] != provider:
            raise RuntimeError(f"{provider} unavailable")
        return net

    cv2.setNumThreads(1)
    return provider, load


def collect(inputs, out, cuda):
    from collect import classify as logits
    from collect import detect as boxes
    from collect import segment as masks

    sources = inputs_at(inputs)
    provider, load = runtime(inputs, cuda)
    boxes(load("tiny.onnx"), inputs, out / "detect.npz")
    masks(load("fcn.onnx"), inputs, out / "segment.npz")
    net = load("mobile.onnx")
    logits(net, inputs, out / "classify.npz")
    logits(net, inputs, out / "fit.npz", "train")
    save(
        out / "evidence.json",
        {
            "inputs": sources,
            "model_provider": provider,
            "ort": ort.__version__,
            "preprocessing_opencv": cv2.__version__,
            "extractor": digest(HERE / "collect.py"),
            "outputs": {name: digest(out / (name + ".npz")) for name in FILES},
        },
    )


def evaluate(driver, inputs, out):
    cv2.setNumThreads(1)
    manifest = json.loads((out / "evidence.json").read_text())
    annotations = inputs / "instances_val2017.json"
    if digest(annotations) != manifest["inputs"][annotations.name] or manifest[
        "extractor"
    ] not in {
        digest(HERE / "collect.py"),
        # Same preprocessing before factoring out the external image iterators.
        "3a834e9f56b006d758cdc8534df66902b8cdb349dce32c8aecd0a05e17053209",
    }:
        raise ValueError("Annotations or extraction changed. Recollect evidence.")
    for name in FILES:
        if digest(out / (name + ".npz")) != manifest["outputs"][name]:
            raise ValueError(f"Evidence changed: {name}")
    results = {}
    for name, job in [("detect", detect), ("segment", segment), ("classify", classify)]:
        with np.load(out / (name + ".npz")) as archive:
            if name == "classify":
                with np.load(out / "fit.npz") as fit:
                    result = job.run(driver, archive, fit, out)
            else:
                result = job.run(driver, archive, annotations, out)
        save(out / (name + ".json"), result)
        results[name] = result
    return {
        "tasks": results,
        "opencv": cv2.__version__,
        "provider": manifest["model_provider"],
        "limitations": [
            "Shared model outputs. This compares postprocessing under the same inference budget. It does not measure end-to-end latency.",
            "COCO val2017 was previously scored in aggregate. The split here isolates tuning but is not a new external test set.",
            "Classification assumes a declared ten-class project. Restricting the eligible labels does not validate open-world predictions.",
            "The fitted probes use Imagenette train. The winning mapped baseline needs no fitting.",
            "No real-model quality claim for interactive prompts, zero-shot text, tracking, 3D, tiled inference or remote services.",
        ],
    }
