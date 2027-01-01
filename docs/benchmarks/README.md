# DidPix benchmarks

[External comparisons on COCO and prepared ONNX sessions](comparisons.md)

<!-- current:start -->
[Run locally](../../benches/README.md) · [Installation](../tutor/install.md) · [Validation](../../val/README.md)

## Current suite

**32 domains · 398 file pairs · 914 kernel cases · 1,418 scenarios**

Native and measurement sources at [`efb19cd`](https://github.com/amupouya/didpix/commit/efb19cd01dc6b6e0fbc18ad483bbe53f3cf96dbe). Each row links to current measurements followed by the earlier report. The dated comparisons below retain their own revisions.

All named cases passed their output checks. The tables give costs on a shared
workstation. They cover every registered test and benchmark file. A file can
exercise several implementation units. These counts do not establish branch
coverage, performance on every dataset or parity with an external library.

### Checks against the previous SDK

The CPU suite compared with [the previous SDK](https://github.com/amupouya/didpix/commit/4b91e66b5bd49f374045c41e7ac1b39673d5f642)
uses identical workload sources for each pair. Of 32 CPU executables, 24 were
byte-identical across builds. The eight changed executables covered 256 paired
cases in tensor, pipe, predict, AutoLabel, Benchmark, Debugger, Inference and
Playground. The [tensor comparison](modules/tensor.md#image-conversion)
includes an independent NumPy reference, consumer results, slower observations
and the limits of the comparison.

The correctness run passed 1,474 CPU tests and 88 tests selected in the
CUDA-enabled build. The two sets overlap. The scenario count below excludes
the separate architecture and integration checks and merges identical names
from both builds.

### Core modules

| Component | File pairs | Kernel cases | Scenarios |
| --- | ---: | ---: | ---: |
| [ann](modules/ann.md#current-run) | 13 | 29 | 56 |
| [buf](modules/buf.md#current-run) | 4 | 8 | 27 |
| [data](modules/data.md#current-run) | 9 | 20 | 54 |
| [eval](modules/eval.md#current-run) | 12 | 26 | 30 |
| [fmt](modules/fmt.md#current-run) | 26 | 52 | 127 |
| [geo](modules/geo.md#current-run) | 49 | 100 | 197 |
| [img](modules/img.md#current-run) | 12 | 30 | 37 |
| [io](modules/io.md#current-run) | 5 | 10 | 23 |
| [mask](modules/mask.md#current-run) | 10 | 30 | 44 |
| [media](modules/media.md#current-run) | 13 | 28 | 44 |
| [model](modules/model.md#current-run) | 15 | 34 | 52 |
| [pipe](modules/pipe.md#current-run) | 15 | 37 | 77 |
| [predict](modules/predict.md#current-run) | 17 | 52 | 68 |
| [raster](modules/raster.md#current-run) | 3 | 7 | 20 |
| [scene](modules/scene.md#current-run) | 9 | 23 | 27 |
| [tensor](modules/tensor.md#current-run) | 9 | 69 | 47 |

### Application libraries

| Component | File pairs | Kernel cases | Scenarios |
| --- | ---: | ---: | ---: |
| [annotator](apps/annotator.md#current-run) | 13 | 26 | 36 |
| [augmentor](apps/augmentor.md#current-run) | 12 | 26 | 31 |
| [autolabel](apps/autolabel.md#current-run) | 13 | 21 | 31 |
| [benchmark](apps/benchmark.md#current-run) | 13 | 13 | 30 |
| [cleaner](apps/cleaner.md#current-run) | 9 | 20 | 25 |
| [converter](apps/converter.md#current-run) | 9 | 19 | 29 |
| [debugger](apps/debugger.md#current-run) | 12 | 27 | 33 |
| [doctor](apps/doctor.md#current-run) | 8 | 18 | 28 |
| [evaluator](apps/evaluator.md#current-run) | 13 | 26 | 33 |
| [explorer](apps/explorer.md#current-run) | 6 | 14 | 22 |
| [inference](apps/inference.md#current-run) | 12 | 24 | 30 |
| [inspector](apps/inspector.md#current-run) | 13 | 28 | 31 |
| [playground](apps/playground.md#current-run) | 12 | 24 | 33 |
| [probe](apps/probe.md#current-run) | 12 | 24 | 31 |
| [review](apps/review.md#current-run) | 12 | 32 | 39 |
| [splitter](apps/splitter.md#current-run) | 8 | 17 | 26 |

### Current method

Linux x86-64, Ryzen 7 3750H, GCC 15.2 and GeForce GTX 1650. Five Release samples per kernel, with a 12 ms target unless overridden by the workload. Three timed Debug samples per scenario after warmup. A test scenario includes its fixture and assertions. Host integration tests and architecture checks are counted separately.

The table reports median and median absolute deviation (MAD) using the stated clock. Wall and units per second are medians of the individual observations. Units are defined in the linked source. Duplicate cases prefer the CPU build. CUDA-only sources use the device build. No speedup or regression is inferred from this unpaired run.

## Earlier experiments
<!-- current:end -->

[Home](../../README.md) · [Tutorial](../tutor/README.md) · [Run locally](../../benches/README.md) · [Method](#method)

## Benchmark application

[Model and workflow measurements](apps/benchmark.md) · 12 families ·
30 CUDA-enabled scenarios · 12 CPU kernels and an optional resident CUDA case.
The report covers paired ONNX Runtime calls, A/A controls, interactive
segmentation, point clouds, video, memory and interrupted work.

## AutoLabel

[AutoLabel report](apps/autolabel.md) · 13 source pairs · 22 Release cases ·
31 Debug scenarios. The new report covers prepared sessions, 3,920 held-out
images on CPU and CUDA, a 10,241-item tail check and an independent
OpenCV comparison. The earlier suite below retains its original revision
and counts.

## Suite snapshot

**16 modules · 14 workflows · 365 paired source files · 850 isolated measurements · 1,314 scenarios**

This snapshot covers native revision [`be42d13`](https://github.com/amupouya/didpix/commit/be42d13e3d39e61d301b94eb74d3abd073180b90).
Each report links to its benchmark and correctness sources. Select a workload
to see its inputs, median, dispersion, elapsed time and processing rate.
The scenario tables show the cost of the corresponding tests separately.

## Highlights

| Task | Input per pass | DidPix | Comparison or check |
|:---|:---|---:|:---|
| [Mask measurements](modules/mask.md#dense-coco-masks) | 36,781 COCO instances | 2.783 s | OpenCV 11.384 s with additional moments |
| [COCO → YOLO](apps/converter.md) | 4,952 images · 36,335 boxes | 768.555 ms | Ultralytics 877.723 ms with independent output checks |
| [Inference stream](apps/inference.md#sustained-cpu-inference) | 10,240 Imagenette JPEGs · batch 8 | 576.7 images/s | Median of four passes with a diagnostic graph and identical scores |
| [Paired 4K copy](modules/tensor.md#packing-a-padded-4k-rgb-image) | 24,883,200 bytes per frame | 4.210 ms | 4.179 ms row-wise memcpy · 192 pairs on shared buffers |
| [Mask partitioning](modules/mask.md) | 5,000 prepared COCO masks | 139.302 ms | Sparse intervals in memory |
| [Detection suppression](modules/predict.md) | 36,335 boxes on a synthetic atlas | 35.253 ms | Retained indices checked against OpenCV DNN |
| [Review association](apps/review.md) | Two passes over the same atlas | 843.800 ms | Identity and overlap checked for every pair |

Explore [CPU and CUDA dispatch](modules/model.md), [direct image packing](modules/img.md),
[workspace reuse](modules/pipe.md), [padded copies](modules/tensor.md) and
[the cost of an early mismatch](apps/debugger.md). Bars within a chart share
one linear scale. Lower elapsed time means faster completion of the named job.

## Modules

| Component | File pairs | Release cases | Debug scenarios |
|:---|---:|---:|---:|
| [ann](modules/ann.md) | 13 | 26 | 52 |
| [buf](modules/buf.md) | 4 | 8 | 27 |
| [data](modules/data.md) | 9 | 20 | 54 |
| [eval](modules/eval.md) | 12 | 26 | 30 |
| [fmt](modules/fmt.md) | 25 | 50 | 125 |
| [geo](modules/geo.md) | 49 | 100 | 197 |
| [img](modules/img.md) | 12 | 30 | 37 |
| [io](modules/io.md) | 5 | 10 | 23 |
| [mask](modules/mask.md) | 10 | 31 | 44 |
| [media](modules/media.md) | 13 | 28 | 44 |
| [model](modules/model.md) | 15 | 33 | 52 |
| [pipe](modules/pipe.md) | 15 | 34 | 76 |
| [predict](modules/predict.md) | 12 | 37 | 43 |
| [raster](modules/raster.md) | 3 | 7 | 20 |
| [scene](modules/scene.md) | 9 | 23 | 27 |
| [tensor](modules/tensor.md) | 9 | 66 | 42 |

## Workflows

| Component | File pairs | Release cases | Debug scenarios |
|:---|---:|---:|---:|
| [annotator](apps/annotator.md) | 13 | 26 | 36 |
| [augmentor](apps/augmentor.md) | 12 | 24 | 29 |
| [cleaner](apps/cleaner.md) | 9 | 20 | 25 |
| [converter](apps/converter.md) | 8 | 16 | 26 |
| [debugger](apps/debugger.md) | 12 | 27 | 33 |
| [doctor](apps/doctor.md) | 8 | 18 | 28 |
| [evaluator](apps/evaluator.md) | 13 | 26 | 33 |
| [explorer](apps/explorer.md) | 6 | 14 | 22 |
| [inference](apps/inference.md) | 12 | 24 | 30 |
| [inspector](apps/inspector.md) | 13 | 28 | 31 |
| [playground](apps/playground.md) | 12 | 24 | 32 |
| [probe](apps/probe.md) | 12 | 24 | 31 |
| [review](apps/review.md) | 12 | 33 | 39 |
| [splitter](apps/splitter.md) | 8 | 17 | 26 |

## Method

- **Machine.** Linux x86-64, AMD Ryzen 7 3750H, GeForce GTX 1650,
  GCC 15.2 and C++20. Each process was pinned to one logical CPU. The system
  was shared and clock speeds were allowed to vary. Dedicated copy and
  inference comparisons ran separately from the concurrent suite builds.
  The COCO export and dense mask results carry forward from unchanged
  drivers. Neither executable links the changed tensor operations.
- **Isolated measurements.** Google Benchmark, Release with `-O3 -DNDEBUG`.
  Five CPU repetitions and three for CUDA-only files, with a 12 ms minimum
  target per run unless the case specifies iterations. Each case checks a
  result. Preparation is outside the timer unless part of the named operation.
  Dataset drivers above use their own documented sampling plans.
- **Scenarios.** Debug builds, one untimed warmup followed by three timed
  CPU repetitions or two on CUDA-only files. Wall times include setup,
  assertions and teardown. Architecture and separate host integration
  checks are outside the file-pair inventory.
- **Statistics.** MAD is the median absolute distance from the median,
  measured in the same units. Rates are medians of the runner's individual
  rates. CPU time measures processor work. Wall time includes waits. Small
  samples and high dispersion limit the precision of comparisons.
- **Coverage.** All 365 component test sources have a measured benchmark
  counterpart. The Debug suite passed 1,369 tests including 61 architecture
  checks. Duplicate CPU cases from the device build are counted once. These
  numbers describe exercised inputs and providers. They establish no
  universal speed ranking or latency guarantee.

## Reproduce

Follow the [runner setup](../../benches/README.md#build). Prepare the
[COCO atlas](../../benches/README.md#spatial-suppression),
[mask runs](../../benches/README.md#brush-strokes-mask-tiling-and-sensor-review)
and [1,746-node ONNX graph](../../benches/README.md#model-inspection-and-execution)
before running the CPU cases. The graph is used for offline inspection.
Execution uses smaller fixtures with known results.

```sh
python benches build/release --repeat 5 --seconds 0.012 --output build/results/cpu
python benches build/debug --scenarios --config Debug --repeat 3 --output build/results/tests
```

With a compatible [CUDA build](../tutor/models.md#optional-nvidia-execution),
repeat the commands in the corresponding Release and Debug trees with
three and two repetitions respectively. Include `model`, `tensor.cuda` and
`apps.inspector` with `DIDPIX_BUILD_BENCHES=ON` for the six CUDA-only files. Use the [coverage command](../../benches/README.md#source-coverage)
to check both pairs of reports. Separate guides cover [COCO export](../../benches/README.md#coco-detection-export),
[dense mask statistics](../../benches/README.md#dense-coco-masks) and
[sustained inference](../../benches/README.md#sustained-image-inference).
For a same-version repeat, pass the same executable for both inference runs.
Use the [paired copy driver](../../benches/README.md#tensor-row-copies) for the shared-buffer measurements.
