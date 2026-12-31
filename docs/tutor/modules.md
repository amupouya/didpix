# Choose a component

[Tutorial](README.md) · [Benchmark reports](../benchmarks/README.md)

See [all installed targets](components.md) for exact CMake names.
Follow a module link to browse its public C++ headers.

| Module | Operations available today |
| --- | --- |
| [buf](../../modules/buf/include/didpix/buf.hpp) | Check buffer sizes, strides, borrowed views and overlap. |
| [io](../../modules/io/include/didpix/io) | Read byte ranges, stream chunks and write files atomically. |
| [tensor](../../modules/tensor/include/didpix/tensor) | Slice views, convert types, quantize, transfer and compare arrays. |
| [geo](../../modules/geo/include/didpix/geo) | Transform coordinates, clip boxes and polygons, project points and query 3D geometry. |
| [mask](../../modules/mask/include/didpix/mask) | Work with dense masks, runs and tiles, edit regions and measure connected components. |
| [raster](../../modules/raster/include/didpix/raster) | Fill polygons, recover contours and measure conversion loss. |
| [img](../../modules/img/include/didpix/img) | Convert color, warp and filter images, measure quality and prepare tensors. |
| [scene](../../modules/scene/include/didpix/scene) | Align sensor timestamps and handle calibration, depth, point clouds, meshes and volumes. |
| [ann](../../modules/ann/include/didpix/ann) | Define label schemas, attach shapes, track objects and manage proposals, reviews and revisions. |
| [media](../../modules/media/include/didpix/media) | Inspect encoded streams, decode regions and frames, and exchange typed arrays and 3D observations. |
| [data](../../modules/data/include/didpix/data) | Page immutable snapshots, filter and group samples, trace origins, validate splits, summarize slices and preview reversible changes. |
| [fmt](../../modules/fmt/include/didpix/fmt) | Read dataset labels, resolve identities, inspect conversion losses and write a checked selection. |
| [pipe](../../modules/pipe/include/didpix/pipe) | Prepare typed graphs, replay augmentation choices, map labels, capture intermediates and deliver ordered batches. |
| [model](../../modules/model/include/didpix/model) | Inspect ONNX models offline, check input conventions and run bounded batches on CPU or NVIDIA GPUs. |
| [predict](../../modules/predict/include/didpix/predict) | Interpret model heads, restore coordinates, merge detections and prepare traceable suggestions. |
| [eval](../../modules/eval/include/didpix/eval) | Score saved predictions, trace errors to objects and compare model or label versions. |

Sixteen workflows expose standalone C++ APIs. [Explorer](../../apps/README.md#explorer)
browses versioned datasets. [Doctor](../../apps/README.md#doctor) checks data quality,
compares reports and previews repairs. [Converter](../../apps/README.md#converter)
previews COCO Instances losses, stages YOLO detection labels and checks
reopened coordinates in original pixels. [Splitter](../../apps/README.md#splitter)
assigns whole groups to reproducible partitions and reports class balance,
holdout conflicts and leakage risks. [Cleaner](../../apps/README.md#cleaner)
checks duplicates, previews reversible quarantine and verifies corrected
images against their transformed labels. [Annotator](../../apps/README.md#annotator)
previews offline edits to images, video tracks and 3D scenes with grouped undo
and recoverable drafts. [Review](../../apps/README.md#review) selects samples for
inspection, preserves independent opinions and traces corrections to their
source evidence. [Evaluator](../../apps/README.md#evaluator) scores saved predictions,
links errors to source objects and separates model changes from label corrections.
[Playground](../../apps/README.md#playground) compares image previews with full replay,
traces annotation changes and inspects registered sensor data.
[Augmentor](../../apps/README.md#augmentor) replays sampled transformations and
identifies which source objects disappear under a given visibility rule.
[Pipeline Debugger](../../apps/README.md#pipeline-debugger) traces recorded changes,
compares branches and replays the upstream steps for a selected output.
[PixelProbe](../../apps/README.md#pixelprobe) estimates preprocessing from calibrated
inputs and checks future captures against a versioned reference.
[Model Inspector](../../apps/README.md#model-inspector) reads ONNX graphs offline,
checks runtime and adapter requirements and supports explicit trial runs.
[Inference Playground](../../apps/README.md#inference-playground) runs prepared detectors,
compares the same frames and delivers versioned suggestions for review.
[AutoLabel](../../apps/README.md#autolabel) reuses prepared models, records
proposal provenance and applies approved edits.
[Benchmark](../../apps/benchmark/README.md) compares workloads and reports
latency, throughput, memory and output agreement.

The C++ library requires no project database. Applications decide how to save
drafts, persist revisions and recover work across sessions.
