# DidPix benchmarks

[Home](../../README.md) · [Tutorial](../tutor/README.md) · [Run locally](../../benches/README.md) · [Method](#method)

**16 modules · 14 workflows · 365 paired source files · 850 isolated measurements · 1,312 scenarios**

This snapshot covers native revision [`bfc9418`](https://github.com/amupouya/didpix/commit/bfc94187268cf5452a8504aa7c8b77c6389ae0d3).
Each report links to its benchmark and correctness sources. Select a workload
to see its inputs, median, dispersion, elapsed time and processing rate.
The scenario tables show the cost of the corresponding tests separately.

## Dataset runs

| Task | Input per pass | DidPix | Comparison or check |
|:---|:---|---:|:---|
| [Mask measurements](modules/mask.md#dense-coco-masks) | 36,781 COCO instances | 2.783 s | OpenCV 11.384 s with additional moments |
| [COCO → YOLO](apps/converter.md) | 4,952 images · 36,335 boxes | 768.555 ms | Ultralytics 877.723 ms with independent output checks |
| [Inference stream](apps/inference.md#sustained-cpu-inference) | 10,240 Imagenette JPEGs · batch 8 | 450.0–454.8 shared, 577.9–594.4 isolated images/s | Identical scores over four passes with a diagnostic graph |
| [Mask partitioning](modules/mask.md) | 5,000 prepared COCO masks | 194.459 ms | Sparse intervals in memory |
| [Detection suppression](modules/predict.md) | 36,335 boxes on a synthetic atlas | 39.803 ms | Retained indices checked against OpenCV DNN |
| [Review association](apps/review.md) | Two passes over the same atlas | 1.006 s | Identity and overlap checked for every pair |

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
| [tensor](modules/tensor.md) | 9 | 66 | 40 |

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
  was shared and clock speeds were allowed to vary. Work on another logical
  CPU could compete for resources on the same physical core.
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
  counterpart. The Debug suite passed 1,367 tests including 61 architecture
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
