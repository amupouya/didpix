# External comparisons

[Benchmark index](README.md) · [Reproduction instructions](../../benches/compare/README.md) · [Input manifests](../../apps/autolabel/val/README.md)

Original native revision [b60af78](https://github.com/amupouya/didpix/commit/b60af785846747ab9455a5fe453169d51ebcbb0b).
Measurements on a shared Linux workstation with a Ryzen 7 3750H and GTX 1650.
These results describe the specified calls, data and builds. They do not rank entire libraries.

## Follow-up on the four slower comparisons

The original measurements below remain tied to their revision. These new paired
runs compare [fb15c32](https://github.com/amupouya/didpix/commit/fb15c32713ef1e5bfd81450f4b39f2348d397aeb) with [ac536ee](https://github.com/amupouya/didpix/commit/ac536ee)
on the same workstation. Both Release clients used the same benchmark sources,
inputs, compiler settings, CPU affinity and linked providers. Every output was
checked. Timings are medians ± median absolute deviations in milliseconds.
The factor divides the other client's median by the new DidPix median.

### Against the previous native implementation

Each pair ran in alternating order after warmup. The image cases used 64 prepared
416 × 416 frames. The exact search covered 1,100,000 synthetic fingerprints with
100,000 injected duplicates. These results exclude loading input data and
transferring results. The pipeline timer includes PNG decoding.

| Operation | Previous ms | Updated ms | Factor | Faster pairs |
|---|---:|---:|---:|---:|
| Byte to float | 19.061 ± 1.144 | 6.750 ± 0.308 | 2.82× | 9/9 |
| Horizontal flip | 18.095 ± 0.614 | 7.106 ± 0.915 | 2.55× | 9/9 |
| Exact pairs | 129.647 ± 2.800 | 39.286 ± 3.753 | 3.30× | 9/9 |
| PNG → RGB NCHW | 218.675 ± 4.166 | 206.729 ± 1.644 | 1.06× | 8/9 |

### Against external clients

This is a separate run with eleven pairs per comparison. Times for the same
operation can vary between runs. The small gap to Albumentations should be
treated as inconclusive. Maximum absolute error was zero in all seven rows.

| Operation | Reference | Updated ms | Reference ms | Factor | Faster pairs |
|---|---|---:|---:|---:|---:|
| Byte to float | numpy | 7.376 ± 0.437 | 17.761 ± 0.780 | 2.41× | 11/11 |
| Exact pairs | numpy | 52.472 ± 6.144 | 114.711 ± 21.320 | 2.19× | 11/11 |
| Horizontal flip | opencv | 7.153 ± 0.729 | 8.797 ± 0.757 | 1.23× | 10/11 |
| Horizontal flip | albumentations | 7.065 ± 0.627 | 7.401 ± 0.527 | 1.05× | 8/11 |
| Horizontal flip | opencv_cpp | 7.419 ± 0.712 | 19.973 ± 0.689 | 2.69× | 11/11 |
| PNG → RGB NCHW | opencv | 231.585 ± 18.435 | 436.834 ± 39.009 | 1.89× | 11/11 |
| PNG → RGB NCHW | opencv_numpy | 246.512 ± 17.550 | 285.797 ± 16.454 | 1.16× | 8/11 |

Use the [comparison runner](../../benches/compare/README.md) with
`--repeat 11 --only cast duplicates flip pipeline` to repeat these rows.

### All 5,000 prepared COCO frames

This check isolated the two changed image operations on raw BGR input. Each
batch of up to 64 frames had a warmup and one timed call for each client.
Client order rotated across the 79 batches. The final cast sweep ran while a low-priority build was active on a separate core. The table sums only the operation
timers. Every result matched its reference, covering 2,595,840,000 values per
operation. This single sweep does not measure PNG decode or model inference.

| Operation | Previous s | Updated s | Reference s | Reference |
|---|---:|---:|---:|---|
| Byte to float | 1.564 | 0.622 | 1.492 | NumPy copyto |
| Horizontal flip | 1.456 | 0.563 | 0.611 | OpenCV Python flip |

### Small image control

On compact 320 × 512 × 3 input the separate benchmark processes measured
70.4 µs before and 75.4 µs after (14 pairs). Padded input measured 77.7 and
77.5 µs. A control sharing the same input and output addresses in one process
measured 94.9 and 95.1 µs compact, 84.6 and 89.6 µs padded (40 pairs of
256 calls). Small inputs retain cached writes. These noisy results leave
a possible small-image slowdown unresolved.

### Where the gains apply

- **Exact search.** For ordered unique sample keys, reverse insertion makes
  each equal-hash chain point to later rows in order. Enumerating those chains
  yields each pair once, in output order. With bounded probing this path costs
  O(n + k) for n records and k pairs. Disordered input retains key validation
  and result sorting. Clustering beyond the probe limit falls back to sorting
  before any output. Nonzero Hamming radii still use band search.
- **Conversion.** SSE2 builds can stream aligned, complete output cache lines
  for long unit-stride runs in large tensors. Every byte is exactly representable
  in float32. The original traversal still owns validation and cancellation.
  Other layouts and platforms retain the portable conversion.
- **Reflection.** Supported x86 builds select SSSE3 at runtime for interleaved
  three-channel byte images. The shuffle reverses pixels and preserves their
  channel order. Other configurations use OpenCV. No global CPU flags, worker
  threads or new runtime dependencies were added.

## Original measurements

### Preparing 5,000 images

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

### Operation results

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

### Prepared ONNX sessions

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

### AutoLabel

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

### Reference environment

Python 3.12, NumPy 2.5.5 with OpenBLAS, OpenCV 4.12 (C++), OpenCV 5.1
(Python default), Albumentations 2.0.8 with OpenCV 4.12, PyTorch 2.6 CPU,
torchvision 0.21 CPU, pycocotools 2.0.11, Pillow 13, tifffile 2026.12.12,
FiftyOne 1.22.1 with database services disabled, Datumaro 1.13.15,
Ultralytics 8.4.266 and ONNX Runtime 1.23.2.
