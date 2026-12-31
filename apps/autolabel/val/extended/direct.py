"""Feed the same source images and recorded click histories through native SlimSAM."""

import struct
import subprocess

import cv2
import numpy as np
from clicks import targets
from common import digest, save


def measure(driver, src, out, cuda):
    cv2.setNumThreads(1)
    records = np.loadtxt(out / "clicks.txt").astype(np.int64)
    scores = np.ones((379, 3))
    cursor = images = 0
    device = "hybrid" if cuda else "cpu"
    with subprocess.Popen(
        [driver, device], cwd=src, stdin=subprocess.PIPE, stdout=subprocess.PIPE
    ) as process:
        for index, (photo, truth, valid) in enumerate(targets(src)):
            w, h = photo.size
            process.stdin.write(struct.pack("=II", w, h))
            process.stdin.write(photo.tobytes())
            count = 0
            while cursor < len(records) and records[cursor, 0] == index:
                _, width, height, step, x, y, positive, _ = records[cursor]
                if (width, height, step) != (w, h, count):
                    raise ValueError("Mismatched click record")
                process.stdin.write(struct.pack("=III", x, y, positive))
                process.stdin.flush()
                pixels = process.stdout.read(w * h)
                if len(pixels) != w * h:
                    raise RuntimeError("Incomplete native mask")
                mask = np.frombuffer(pixels, dtype="u1").reshape(h, w) != 0
                scores[index, step] = (mask & truth).sum() / (
                    (mask | truth) & valid
                ).sum()
                count += 1
                cursor += 1
            if count == 0:
                raise ValueError("Missing click history")
            # A host-perfect mask ends its prompt history. Carry the last native result too.
            scores[index, count:] = scores[index, count - 1]
            process.stdin.write(struct.pack("=III", 0, 0, 2))
            images += 1
            if images % 50 == 0 or images == 1:
                print(images, scores[:images].mean(0), flush=True)
        process.stdin.close()
        if process.wait() or images != len(scores) or cursor != len(records):
            raise RuntimeError("Incomplete native SAM validation")
    result = {
        "images": images,
        "clicks": cursor,
        "iou": scores.tolist(),
        "provider": device,
        "history": digest(out / "clicks.txt"),
        "driver": digest(driver),
    }
    save(out / "sam.json", result)
    print(images, scores.mean(0), flush=True)
