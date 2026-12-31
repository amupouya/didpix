"""External AutoLabel validation. One collection can serve multiple native builds."""

import subprocess
from contextlib import chdir
from pathlib import Path

from common import digest, save
from scoring import evaluate as replay

CHECKSUM = Path(__file__).with_name("inputs.sha256").resolve()
EVIDENCE = (
    "clicks.txt",
    "embedding.bin",
    "masks.bin",
    "iou.npy",
    "clip.onnx",
    "terms.txt",
    "terms.bin",
    "photos.bin",
    "zero.npz",
    "tracks.txt",
    "track.json",
    "parts.onnx",
    "points.bin",
    "reference.bin",
)


def check_inputs(src):
    for line in CHECKSUM.read_text().splitlines():
        expected, name = line.split(maxsplit=1)
        if digest(src / name) != expected:
            raise ValueError(f"Unrecognized input: {name}")


def collect(inputs, out, cuda):
    import clicks
    import parts
    import tracks
    import zero

    if not __debug__:
        raise RuntimeError("Run validation without -O")
    src = (inputs / "extended").resolve()
    check_inputs(src)
    provider = "CUDAExecutionProvider" if cuda else "CPUExecutionProvider"
    with chdir(out):
        Path("evidence.json").unlink(missing_ok=True)
        clicks.measure(src, provider)
        zero.measure(src, provider)
        parts.measure(src)
        tracks.measure(src)
        save(
            Path("evidence.json"),
            {
                "provider": provider,
                "inputs": digest(CHECKSUM),
                "files": {name: digest(name) for name in EVIDENCE},
            },
        )


def evaluate(driver, inputs, out):
    segment = driver.resolve()
    with chdir(out):
        return replay(segment, EVIDENCE, CHECKSUM)


def native(driver, inputs, out, mode, data):
    """Run new experiments only on explicit request. Replay consumes immutable click histories."""
    import json

    from scoring import check_paired, native_results

    sam = driver.resolve().with_stem(driver.stem + "_sam")
    app = driver.resolve().with_stem(driver.stem + "_extended")
    src = (inputs / "extended").resolve()
    if mode == "replay":
        previous = json.loads((out / "native/results.json").read_text())
        check_paired(out, previous)
    else:
        import association
        import direct

        check_inputs(src)
        association.measure(app, src, out)
        direct.measure(sam, src, out, mode == "hybrid")
    measured = json.loads((out / "sam.json").read_text())
    tracking = json.loads((out / "association.json").read_text())
    if (
        measured["driver"] != digest(sam)
        or measured["history"] != digest(out / "clicks.txt")
        or tracking["driver"] != digest(app)
    ):
        raise ValueError(
            "Native driver or reference changed. Run --native cpu or --native hybrid again."
        )
    replayed = subprocess.check_output([app, "linked"], cwd=out, text=True).strip()
    if replayed != tracking["checks"]:
        raise ValueError("Track extensions changed")
    native_results(out, measured, tracking, data)
