# External comparisons

[Benchmark index](README.md) · [Reproduction instructions](../../benches/compare/README.md) · [Input manifests](../../apps/autolabel/val/README.md)

Native revision [b60af78](https://github.com/amupouya/didpix/commit/b60af785846747ab9455a5fe453169d51ebcbb0b).
Measurements on a shared Linux workstation with a Ryzen 7 3750H and GTX 1650.
These results describe the specified calls, data and builds. They do not rank entire libraries.

## Preparing 5,000 images

The input was the full set of COCO val2017 frames prepared at 416 × 416 and
losslessly encoded as PNG. Each client decoded, flipped horizontally and
produced RGB float32 NCHW scaled by 1/255. The reference used OpenCV decode
and a strided NumPy multiply. The runner checked all 2,595,840,000 values
per pass, with zero maximum difference. It measured both orders within each
of 79 batches, with 64 frames per batch and eight in the last one.

| First client in each batch | DidPix (s) | OpenCV + NumPy (s) |
|---|---:|---:|
| DidPix | 20.396 | 24.645 |
| Reference | 20.239 | 24.388 |
| Mean | 20.318 | 24.517 |

DidPix took **17.1% less time** on average (246.1 vs 203.9 frames/s).
This excludes PNG encoding, file reads, process startup, result transfer,
validation and inference. It measures the combined preprocessing work.
Two orders on the same machine are insufficient for a universal speed claim.

## Operation results

Each row uses one warmup followed by seven paired measurements in alternating
order. Workers ran separately with single-thread settings on the same CPU core.
The times in milliseconds show the median ± median absolute deviation.
The factor divides reference time by DidPix time. **Below 1 means DidPix took longer.**
Peak resident memory includes the entire process, imported packages, inputs
and outputs. Error is the maximum absolute difference across the complete output.

| Operation | Reference | Units | DidPix ms | Reference ms | Factor | Peak MiB D / R | Error |
|---|---|---:|---:|---:|---:|---:|---:|
| cast | numpy | 33,226,752 | 22.507 ± 1.229 | 20.611 ± 0.606 | 0.916× | 166.5 / 187.0 | 0 |
| iou | numpy | 1,048,576 | 17.003 ± 1.065 | 35.080 ± 1.771 | 2.063× | 39.9 / 69.3 | 3.33e-16 |
| iou | torchvision | 1,048,576 | 17.025 ± 1.078 | 79.360 ± 2.985 | 4.661× | 40.0 / 350.0 | 3.33e-16 |
| iou | pycocotools | 1,048,576 | 15.074 ± 0.384 | 17.665 ± 0.241 | 1.172× | 39.9 / 36.9 | 6.66e-16 |
| iou | fiftyone | 1,048,576 | 14.750 ± 0.541 | 1483.101 ± 68.948 | 100.550× | 39.9 / 240.4 | 6.66e-16 |
| mask | numpy | 1,024 | 18.434 ± 0.292 | 42.428 ± 0.215 | 2.302× | 72.0 / 97.4 | 0 |
| mask | opencv | 1,024 | 18.558 ± 0.599 | 64.095 ± 1.138 | 3.454× | 72.1 / 107.6 | 2.84e-14 |
| flip | opencv | 64 | 18.094 ± 0.547 | 7.391 ± 0.419 | 0.408× | 71.7 / 107.0 | 0 |
| flip | albumentations | 64 | 19.213 ± 0.296 | 7.607 ± 0.450 | 0.396× | 71.6 / 321.3 | 0 |
| flip | opencv_cpp | 64 | 17.864 ± 0.327 | 19.898 ± 0.771 | 1.114× | 71.6 / 71.8 | 0 |
| pack | numpy | 64 | 20.088 ± 0.418 | 31.643 ± 0.808 | 1.575× | 166.5 / 187.0 | 0 |
| pack | opencv | 64 | 23.106 ± 3.031 | 137.629 ± 2.309 | 5.956× | 166.4 / 328.5 | 0 |
| png | opencv | 64 | 190.348 ± 3.264 | 268.390 ± 1.779 | 1.410× | 55.1 / 91.3 | 0 |
| png | pillow | 64 | 190.019 ± 2.748 | 267.884 ± 0.871 | 1.410× | 55.0 / 83.4 | 0 |
| tiff | tifffile | 17,305,600 | 6.912 ± 1.101 | 14.985 ± 0.642 | 2.168× | 42.0 / 128.5 | 0 |
| coco | pycocotools | 5,000 | 329.215 ± 1.478 | 566.593 ± 11.378 | 1.721× | 20.3 / 177.6 | 0 |
| coco | datumaro | 5,000 | 332.411 ± 2.153 | 2236.453 ± 16.481 | 6.728× | 20.4 / 261.8 | 0 |
| conflicts | numpy | 36,781 | 8.441 ± 0.151 | 221.698 ± 2.892 | 26.264× | 12.2 / 32.6 | 0 |
| conflicts | fiftyone | 36,781 | 8.355 ± 0.049 | 1983.443 ± 112.498 | 237.400× | 12.2 / 297.4 | 0 |
| duplicates | numpy | 1,100,000 | 134.229 ± 1.522 | 96.127 ± 2.173 | 0.716× | 96.3 / 60.7 | 0 |
| pipeline | opencv | 64 | 228.298 ± 3.149 | 411.448 ± 5.893 | 1.802× | 182.1 / 344.9 | 0 |
| pipeline | opencv_numpy | 64 | 229.746 ± 4.908 | 270.349 ± 2.722 | 1.177× | 182.1 / 187.0 | 0 |

- The dense IoU workload combines normalized boxes across images. The conflict scan
  uses real image and category groups and counts earlier boxes with IoU above 0.9.
  Python grouping and FiftyOne object operations contribute to the reference times.
- Mask measurement covers 1,024 rasterized annotations at 256 × 256. PNG, flip,
  pack and pipeline use the first 64 frames. TIFF uses one uncompressed tiled page.
  COCO indexing includes opening the file. Datumaro also builds annotation objects.
- The loss on horizontal flip depends on the comparison build. The direct C++ control
  uses the same OpenCV as DidPix. The Python wheels use different binaries.
- The conversion writes uint8 values to preallocated float32 storage. Duplicate
  pairing uses synthetic keys with at most two occurrences. The general Cleaner API
  handles larger groups. This test excludes image hashing and pixel confirmation.

## Prepared ONNX sessions

One prepared session per client, four warmups, alternating order, host input
and output. The direct client uses ONNX Runtime. MobileNetV2 processed 3,925
images in batches of eight with a final five. YOLOX-Tiny processed 5,000
images individually. All raw outputs were finite and equal within each pair.
Hybrid permits both CUDA and CPU placement. Each profile ran once, so small
time differences cannot establish a repeatable speedup or regression.

| Model | Provider | DidPix (s) | Direct (s) | Time delta |
|---|---|---:|---:|---:|
| MobileNetV2 | cpu | 70.131 | 69.710 | +0.60% |
| MobileNetV2 | hybrid | 9.115 | 8.887 | +2.57% |
| YOLOX-Tiny | cpu | 775.223 | 776.803 | -0.20% |
| YOLOX-Tiny | hybrid | 36.516 | 36.425 | +0.25% |

## AutoLabel

The clients used the same 671,716 frozen YOLOX-Tiny candidates on 3,983
images outside calibration. Class-aware NMS used IoU 0.65 with a cap of
100 proposals. Voting refines coordinates after selection. AP is on a
0–100 scale. This evaluates postprocessing on one split.

| Policy | AP | AP50 | AP75 |
|---|---:|---:|---:|
| DidPix | 32.789 | 49.814 | 34.726 |
| Vote | 32.980 | 49.930 | 35.049 |
| OpenCV | 32.789 | 49.814 | 34.726 |
| Ultralytics | 32.789 | 49.814 | 34.726 |

## Reference environment

Python 3.12, NumPy 2.5.5 with OpenBLAS, OpenCV 4.12 (C++), OpenCV 5.1
(Python default), Albumentations 2.0.8 with OpenCV 4.12, PyTorch 2.6 CPU,
torchvision 0.21 CPU, pycocotools 2.0.11, Pillow 13, tifffile 2026.12.12,
FiftyOne 1.22.1 with database services disabled, Datumaro 1.13.15,
Ultralytics 8.4.266 and ONNX Runtime 1.23.2.
