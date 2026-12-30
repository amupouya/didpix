"""Measure the public converter after loading its Python dependencies."""

import sys
import time

from ultralytics.data.converter import convert_coco

if __name__ == "__main__":
    start = time.perf_counter_ns()
    convert_coco(
        labels_dir=sys.argv[1], save_dir=sys.argv[2], use_segments=False, cls91to80=True
    )
    print(time.perf_counter_ns() - start)
