"""Check all 5,000 COCO frames in bounded PNG batches with two measured orders."""

import argparse
import hashlib
import json
from pathlib import Path
from tempfile import TemporaryDirectory

import cv2
import numpy as np
from run import measure


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ("binary", "frames", "output"):
        parser.add_argument(key, type=Path)
    parser.add_argument("--scratch", type=Path)
    args = parser.parse_args()
    args.repeat = 2
    args.paths = {}
    cv2.setNumThreads(1)
    if args.frames.stat().st_size != 5000 * 416 * 416 * 3:
        raise ValueError("Expected the full COCO frame stream")
    results = []
    with args.frames.open("rb") as src:
        for start in range(0, 5000, 64):
            n = min(64, 5000 - start)
            batch = np.fromfile(src, dtype="u1", count=n * 416 * 416 * 3).reshape(
                n, 416, 416, 3
            )
            with TemporaryDirectory(dir=args.scratch) as folder:
                args.fixtures = Path(folder)
                png = args.fixtures / "png"
                png.mkdir()
                for i, img in enumerate(batch):
                    if not cv2.imwrite(
                        str(png / f"{i}.png"), img, [cv2.IMWRITE_PNG_COMPRESSION, 1]
                    ):
                        raise OSError("Failed to prepare PNG input")
                result = measure(
                    args, "pipeline", "opencv_numpy", args.fixtures, frames=n
                )
                result.update(first=start, sha256=hashlib.sha256(batch).hexdigest())
                results.append(result)
            args.output.write_text(json.dumps(results, indent=2, allow_nan=False))
            print(start + n, flush=True)


if __name__ == "__main__":
    main()
