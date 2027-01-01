# Native benchmarks

[Current measurements](../docs/benchmarks/README.md) · [C++ tutorial](../docs/tutor/README.md)

Each implemented app and module owns its `benches/` directory next to
`tests/`. A benchmark executable depends only on the selected component,
its providers and Google Benchmark. Production libraries never link to the
measurement harness.

## Build

Install [Google Benchmark](https://github.com/google/benchmark) 1.8 or later
in a local prefix. Use the same compiler, provider configuration, CPU
affinity and build type for both versions. From the repository root, with
the local Python 3.12 environment active, run

```sh
cmake --preset release -DDIDPIX_BUILD_BENCHES=ON \
  -Dbenchmark_DIR="$VIRTUAL_ENV/opt/benchmark/lib/cmake/benchmark"
cmake --build --preset release --target benches --parallel 1
python benches build/release
```

For one target, build `bench.apps.review` or `bench.modules.buf` and pass
`--only 'bench[.]apps[.]review$'` or `--only 'bench[.]modules[.]buf$'`
to the runner. You can also run the executable directly with
`--benchmark_filter`. A selective component build exposes only available
families. Building a library alone never builds the benchmark executable.

## Two measurements

* **Kernel runs** use prepared inputs and a result check. Each benchmark
  verifies a known invariant during warmup and measurement. Names carry
  input dimensions. PNG cases use side length in pixels and a storage flag
  of 0 for memory and 1 for an already open file. These measure a warm file
  path. Review queue flags select uniform (0) or ranked (1) sampling.
  The atomic writer uses a private scratch directory and wall time.
* **Scenarios** time every enabled GoogleTest case from setup through teardown.
  They include input preparation, assertions, exceptions and any I/O in
  the test. Process startup and discovery stay outside the sample. The
  first repetition is a warmup. Its failure still invalidates the run.
  Use these results to locate expensive workflows. A scenario time cannot
  establish the speed of a particular algorithm.

Enable tests in the same build to collect scenarios. For example, an
independent buffer build needs only the buffer component and test tools.

```sh
cmake -S . -B build/buf-perf -DCMAKE_BUILD_TYPE=Release \
  -DDIDPIX_COMPONENTS=buf -DDIDPIX_BUILD_TESTS=ON -DDIDPIX_BUILD_BENCHES=ON \
  -Dbenchmark_DIR="$VIRTUAL_ENV/opt/benchmark/lib/cmake/benchmark"
cmake --build build/buf-perf --parallel 1
python benches build/buf-perf --scenarios --repeat 5
python benches build/buf-perf --scenarios --file batch.cpp --output build/buf-perf/batch
```

`--only` selects executables. `--file` filters reported cases in either mode.
CUDA-only files require a CUDA test build and a compatible device. A missing
executable, skipped case, wrong result or incomplete set of repetitions
returns an error. The runner writes separate HTML and JSON reports for
the run, each target and each instrumented source under the build directory.
An explicit `--output` sets a separate destination.

## Source coverage

Combine full scenario and kernel output directories, including separate CPU
and device builds as needed. Use reports generated from the same revision.

```sh
python benches coverage build/debug/results/scenarios build/release/results/kernels \
  --output build/results/coverage
```

The command writes `index.html` and `coverage.json`. It exits with status 1
if any test file lacks a measured, passing counterpart or any supplied case
fails, is skipped or exceeds its configured budget. A missing source differs
from a source present but not measured. A file counts once even when several
providers exercise it. A filtered report alone cannot certify unreported
cases. Unattributed measurements are errors.

## Model inspection and execution

The default graph is the tracked affine fixture. For a larger offline
workload, point the runner at the ONNX 1.19.1 backend test graph. It has
1,746 nodes and lightweight test weights. Its digest and expected counts
are fixed in `common/onnx_fixture.hpp`. The harness never downloads models.

```sh
export DIDPIX_BENCH_DENSENET="$VIRTUAL_ENV/lib/python3.12/site-packages/onnx/backend/test/data/light/light_densenet121.onnx"
python benches build/release --only '^bench[.](apps[.]inspector|modules[.]model)$' \
  --repeat 7 --seconds 0.05 --output build/model-report
```

Graph parsing, inspection of a prepared graph, binding, warm session
dispatch and row-window scheduling are measured separately. Runtime cases
execute the affine graph with a fixed session outside the timed loop.
Batch arguments are total rows and maximum rows per dispatch. Uneven
counts exercise the final short window. These cases measure invocation
overhead and tensor traffic. They cannot predict trained model throughput.

With `DIDPIX_WITH_ORT=OFF` only offline cases are registered. For device
measurements use a CUDA-enabled build, a compatible GPU and the matching
`--config`. Compare identical provider settings and build types.

## Spatial suppression

The optional atlas fixture places each COCO image on a separate 1,024 pixel
tile. It keeps the original box sizes and uses synthetic descending scores.
OpenCV DNN supplies a class-agnostic reference at IoU 0.5. Every retained
index must match. This stresses sparse mosaics with many survivors. It is
not an accuracy test or a model throughput measurement.

```sh
export DIDPIX_BENCH_NMS="$PWD/build/atlas.txt"
python modules/predict/benches/atlas.py /path/to/instances_val2017.json "$DIDPIX_BENCH_NMS"
python benches build/release --only '^bench[.]modules[.]predict$' --repeat 5
```

The generator requires OpenCV Python with DNN in the local environment.
Its reported time includes the Python call and list conversion. Use the
paired C++ runs for direct speed comparisons. Prepare the fixture once
and use the same file for both builds.

## Review association

The optional COCO atlas above also enables `ReviewAtlas` in
`bench.apps.review`. Both passes use the same tiled boxes in one class.
The benchmark raises the pair limit to the square of the input count,
then checks every matched identity and unit overlap. This isolates
association at high object counts. The separate `ReconcileRows` benchmark
moves boxes, reverses input order and changes one in four labels.

```sh
DIDPIX_BENCH_NMS="$PWD/build/atlas.txt" python benches build/release \
  --only '^bench[.]apps[.]review$' --repeat 5
```

## Tensor row copies

`PackPitchedRGB<false>` copies padded 1080p and 4K RGB frames into compact
storage. `PackPitchedRGB<true>` uses direct row-wise `memcpy` as a control.
Both versions check every output row against its active source bytes
outside the timed loop.

For a closer comparison use the [paired copy driver](../modules/tensor/benches/pitch/main.cpp).
Both implementations use the same source and destination addresses. A pass
initializes the destination to a sentinel, times only the copy, then verifies
each active byte. One warmup per implementation precedes 48 alternating
pairs per resolution. The final column times a separate checked traversal
without copying pixels. It is a diagnostic and cannot be subtracted from
the copy time to isolate memory bandwidth.

```sh
cmake --build --preset release --target bench.tensor.pitch --parallel 1
mkdir -p build/results
for run in 1 2 3 4
do
  build/release/benches/bench.tensor.pitch > "build/results/pitch-$run.csv"
done
```

Group records by height. Compute the median of `didpix_ns / memcpy_ns`
within each group. Even pair numbers run the control first. The separate
Google Benchmark cases above use independent buffers and timing loops.

## Paired comparisons

See [external comparisons](compare/README.md) for the optional COCO, image, tensor,
annotation and prepared-runtime clients.

Use the same benchmark sources for both builds. Keep the two sets of
executables in separate build trees, with their corresponding libraries.
For a regression budget of 5 percent, run

```sh
python benches build/release --baseline build/before/benches \
  --repeat 9 --seconds 0.03 --max-regression 5 --output build/comparison
```

The runner alternates execution order for successive pairs. It requires
matching case names, computes each candidate time divided by its paired
baseline and reports the median change. A positive change means more time.
The output includes raw CPU and elapsed times, iteration counts, throughput,
median absolute deviation and the number of slower pairs. The budget is
optional and applies only to the benchmark command. Timing never determines
a correctness test result. Inspect the distribution and repeat noisy
measurements before accepting or reverting an optimization.

## Adding coverage

A registered C++ test source automatically contributes all its cases to
the scenario report. For an isolated kernel, add a C++ file in the
component's `benches/` directory. Use the same basename as the corresponding test,
such as `modules/geo/benches/boxes_measure.cpp`. The registered test owner
selects the provider, including optional backends. Separate preparation from the timed loop, choose
several sizes and verify an expected result that does not depend on the
implementation under test. Declare additional fixture dependencies only
on the benchmark target.

## COCO detection export

Use the original `annotations/instances_val2017.json` from the official
[COCO 2017 annotations](https://s3.amazonaws.com/images.cocodataset.org/annotations/annotations_trainval2017.zip).
This separate Linux comparison requires GNU time and Ultralytics in the
local Python environment. The recorded reference version is 8.4.266.

```sh
cmake --build --preset release --target bench.converter.coco --parallel 1
python apps/converter/benches/coco/compare.py /path/to/instances_val2017.json \
  build/release/benches/bench.converter.coco --output build/results/coco
```

Add `--before /path/to/previous/executable` for a three-way comparison with
the same driver. The runner checks the source digest and prepares identical
non-crowd box records for both tools. It excludes masks and empty images.
It times reading, converting and writing labels in fresh directories. The
DidPix driver also reopens the staged labels. An independent checker runs
outside the timer and validates every class and coordinate. Inspect
`index.html` and `results.json` in the output directory. A slower or tied
median against Ultralytics exits with status 1 after saving the results.

## Packing and pipeline storage

In `modules/img/benches/prep.cpp`, the first template argument selects
direct packing (true) or a separate float normalization and quantization
(false). Both use preallocated buffers and verify every signed output code.
In `modules/pipe/benches/run.cpp`, true reuses a workspace and false starts
with fresh storage. This measures a two-stage copy pipeline. Neither
measurement includes executing a model.

## Sustained image inference

Use the [Imagenette 160 archive](https://s3.amazonaws.com/fast-ai-imageclas/imagenette2-160.tgz)
from [fast.ai](https://github.com/fastai/imagenette). Enable ONNX Runtime,
the JPEG decoder and benchmarks in both Release builds. Build the same
driver against both revisions. The Python 3.12 environment needs NumPy,
Pillow and ONNX. The Linux runner uses GNU time.

```sh
cmake --build --preset release --target bench.inference.volume --parallel 1
python apps/inference/benches/volume/compare.py /path/to/imagenette2-160.tgz \
  /path/to/baseline/bench.inference.volume build/release/benches/bench.inference.volume \
  --pairs 4 --output build/results/inference-volume
```

The driver streams 10,240 distinct JPEG payloads in batches of eight through
one CPU session per process. The generated ONNX graph returns a score based
on mean intensity. This measures the cost of the application workflow with
a small diagnostic graph. It gives no estimate of trained detector speed.
The report records every batch, checks the complete score streams for
equality, and includes the initial dispatch. The first pair runs the current
build first. Each subsequent pair reverses execution order. Keep the CPU
affinity fixed and avoid concurrent work on the same physical core.

For multiple pairs, each `pair-N/` contains a chart and the raw batch data.
`summary.json` reports median elapsed time, read and decode time, dispatch
time, throughput, batch p95 and peak RSS. The change is the median of the
within-pair elapsed time ratios minus one, expressed as a percentage.
A positive number means more elapsed time. All score digests must match.
Omitting `--pairs` writes one pair directly in the output directory.

## Dense COCO masks

Measure area, tight bounds and pixel-center centroid on every COCO val2017
instance, including crowd masks. Prepare the input once using NumPy and
pycocotools in the local environment. Enable OpenCV core and imgproc, zlib
and benchmarks. Build the same driver against the baseline and current
mask libraries. Use the same compiler, build type and CPU affinity.

```sh
set -e
cmake --build --preset release --target bench.mask.coco --parallel 1
d=build/results/mask
mkdir -p "$d"
python modules/mask/benches/coco/prepare.py /path/to/instances_val2017.json "$d/input.bin"
old=/path/to/baseline/bench.mask.coco
new=build/release/benches/bench.mask.coco
"$old" "$d/input.bin" > "$d/old1.txt"
"$new" "$d/input.bin" > "$d/new1.txt"
"$new" "$d/input.bin" > "$d/new2.txt"
"$old" "$d/input.bin" > "$d/old2.txt"
python modules/mask/benches/coco/report.py --pair "$d/old1.txt" "$d/new1.txt" \
  --pair "$d/old2.txt" "$d/new2.txt" --output "$d/report"
```

Preparation checks the annotation digest and creates a new file. Each driver
alternates DidPix and OpenCV on batches of up to 32 decoded masks and checks
every result against NumPy outside the timer. OpenCV computes higher moments
as well. The report saves individual batch timings and an HTML chart before
returning a nonzero status if DidPix ties or loses to either control.

## Brush strokes, mask tiling and sensor review

Build `bench.modules.mask` and `bench.apps.review` in the Release tree.
For a [paired comparison](#paired-comparisons), use identical benchmark
sources in both builds and keep the two library implementations separate.

For the optional COCO workload, use NumPy and pycocotools in the local
environment. The preparation script verifies the val2017 annotation digest
and creates a new file. Use a fresh output filename on each preparation.

```sh
mkdir -p build/results
export DIDPIX_BENCH_MASKS="$PWD/build/results/val2017-runs.txt"
python modules/mask/benches/coco/tiles.py /path/to/instances_val2017.json "$DIDPIX_BENCH_MASKS"
python benches build/release --only '^bench[.](modules[.]mask|apps[.]review)$' \
  --repeat 5 --seconds 0.012 \
  --output build/results/mask-review
```

The runner writes HTML and JSON. For focused runs pass
`--benchmark_filter='^(Draw|Partition)'` to each mask executable and
`--benchmark_filter='^MeasureSensor'` to each review executable. Keep
CPU affinity fixed and alternate the order of the two builds.

* `PartitionCoco` treats all labelled instances in each image as one binary
  foreground, including crowds. It checks each 128 × 128 block count against
  a dense NumPy oracle. The measurement includes partitioning and destroying
  all 5,000 grids. Fixture parsing, polygon decoding and run construction
  happen outside the timer.
* `DrawDisjointDisks` uses non-overlapping radius-three disks.
  `DrawRevisitedDisks` visits a permuted grid twice. The argument counts
  unique centers, so 32,768 centers produce 65,536 stamps.
* `MeasureSensorResiduals` uses visible points with pixel and depth evidence.
  `MeasureSensorGaps` removes the sample, point or depth on three of every
  four records, respectively. Neither case includes sensor I/O.

## Compare image conversion

The [frame comparison](../modules/tensor/benches/cast.py) measures prepared
uint8 to float32 conversion for 1080p, 4K and padded 4K images. Use a local
Python environment with NumPy installed. Run on an otherwise idle machine
with a consistent CPU affinity and worker count.

```sh
cmake --build build/release --target bench.modules.tensor --parallel 1
python modules/tensor/benches/cast.py build/release/benches/bench.modules.tensor \
  --repeat 12 > build/release/cast.json
```

To compare two native versions, add `--baseline /path/to/bench.modules.tensor`.
Build both binaries with the same benchmark sources and compiler options,
changing only the provider under test. The older executable must include
the same `CastFrame` cases. Keep both runs on the same machine. The JSON
retains individual wall times, medians and paired ratios. The NumPy
comparison is specific to an exact conversion with separate output storage.
