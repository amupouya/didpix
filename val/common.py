"""Small shared contract for paired, offline validation jobs."""

import hashlib
import json
import subprocess
from pathlib import Path

import numpy as np


def partition(ids):
    """Stable 20% calibration split, independent of input order, model and labels."""
    keys = list(map(str, ids))
    if len(set(keys)) != len(keys):
        raise ValueError("Duplicate sample ID")
    bucket = [
        int.from_bytes(
            hashlib.sha256(("didpix-val-v1/" + k).encode()).digest()[:8], "big"
        )
        % 5
        for k in keys
    ]
    tune = np.array(bucket) == 0
    if not tune.any() or tune.all():
        raise ValueError("Need both calibration and evaluation samples")
    return tune


def native(driver, data, *args):
    return subprocess.run(
        [driver, *map(str, args)], input=data, stdout=subprocess.PIPE, check=True
    ).stdout


def save(path, data):
    text = json.dumps(data, allow_nan=False, indent=2)
    temp = path.with_suffix(".tmp")
    temp.write_text(text + "\n")
    temp.replace(path)


def digest(path):
    with Path(path).open("rb") as f:
        return hashlib.file_digest(f, "sha256").hexdigest()
