"""Build a tiled COCO box workload and an independent OpenCV NMS reference."""

import argparse
import json
import statistics
import time
from pathlib import Path

import cv2


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("instances", type=Path)
    parser.add_argument("output", type=Path)
    parser.add_argument("--repeat", type=int, default=3)
    args = parser.parse_args()
    if args.repeat < 1:
        parser.error("--repeat must be positive")

    data = json.loads(args.instances.read_bytes())
    tiles = {item["id"]: i for i, item in enumerate(data["images"])}
    boxes = []
    for row in data["annotations"]:
        tile = tiles[row["image_id"]]
        x, y, w, h = row["bbox"]
        if w > 0 and h > 0:
            boxes.append([1024 * (tile % 72) + x, 1024 * (tile // 72) + y, w, h])
    # Confidence is synthetic. Positive, distinct scores give both
    # implementations the same ordering after conversion to binary32.
    if not 0 < len(boxes) <= 1 << 20:
        parser.error("Expected between 1 and 2^20 valid COCO boxes")
    scores = [1 - i / (1 << 21) for i in range(len(boxes))]
    cv2.setNumThreads(1)
    times = []
    expected = None
    for _ in range(args.repeat):
        start = time.perf_counter()
        kept = cv2.dnn.NMSBoxes(boxes, scores, 0.0, 0.5)
        times.append(time.perf_counter() - start)
        if expected is not None and expected != list(kept):
            raise RuntimeError("OpenCV returned inconsistent results")
        expected = list(kept)

    with args.output.open("w", encoding="ascii") as output:
        print(len(boxes), len(expected), file=output)
        for (x, y, w, h), score in zip(boxes, scores, strict=True):
            print(x, y, x + w, y + h, score, file=output)
        print(*expected, file=output)
    print(
        json.dumps(
            {
                "opencv": cv2.__version__,
                "boxes": len(boxes),
                "kept": len(expected),
                "seconds": times,
                "median": statistics.median(times),
            }
        )
    )


if __name__ == "__main__":
    main()
