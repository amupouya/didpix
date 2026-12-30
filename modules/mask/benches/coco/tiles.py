"""Prepare scanlines and independent tile counts from COCO instance masks."""

import argparse
import hashlib
from pathlib import Path

import numpy as np
from prepare import DIGEST
from pycocotools import mask
from pycocotools.coco import COCO


def prepare(instances: Path, output: Path) -> None:
    if hashlib.sha256(instances.read_bytes()).hexdigest() != DIGEST:
        raise ValueError("Expected COCO 2017 validation instance annotations")
    data = COCO(instances)
    total = 0
    with output.open("x", encoding="ascii") as stream:
        print(len(data.imgs), file=stream)
        for key, image in sorted(data.imgs.items()):
            height, width = image["height"], image["width"]
            regions = [data.annToRLE(a) for a in data.imgToAnns[key]]
            if regions:
                pixels = mask.decode(mask.merge(regions))
            else:
                pixels = np.zeros((height, width), dtype=np.uint8)

            # Block occupancy comes directly from pixels, before run encoding.
            padded = np.pad(pixels, ((0, -height % 128), (0, -width % 128)))
            blocks = padded.reshape(padded.shape[0] // 128, 128, -1, 128)
            count = np.count_nonzero(blocks.any(axis=(1, 3)))
            y, x = np.nonzero(np.diff(pixels, axis=1, prepend=0, append=0))
            rows = np.column_stack((y[::2], x[::2], x[1::2]))
            total += len(rows)
            print(width, height, len(rows), count, file=stream)
            np.savetxt(stream, rows, fmt="%d")
    print(f"{len(data.imgs)} images, {len(data.anns)} annotations, {total} runs")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("instances", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    prepare(args.instances, args.output)
