<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/banner-dark.svg">
    <img src="assets/banner-light.svg" alt="DidPix" width="520">
  </picture>
</p>

<h1 align="center">DidPix</h1>
<p align="center">C++ tools for computer vision data, from pixel buffers to 3D annotations.</p>
<p align="center">
  <a href="https://github.com/amupouya/didpix/tree/dev"><img alt="Status: dev" src="https://img.shields.io/badge/status-dev-00a880"></a>
  <img alt="C++20" src="https://img.shields.io/badge/C%2B%2B-20-2867ac">
  <a href="CMakeLists.txt"><img alt="CMake 3.25 or newer" src="https://img.shields.io/badge/CMake-3.25%2B-45556c"></a>
  <a href="LICENSE"><img alt="MIT license" src="https://img.shields.io/badge/license-MIT-00a880"></a>
</p>

<p align="center">
  <a href="#quickstart">Quickstart</a> ·
  <a href="#modules">Modules</a> ·
  <a href="#media-profiles">Media profiles</a> ·
  <a href="#dataset-formats">Dataset formats</a> ·
  <a href="#pipelines">Pipelines</a> ·
  <a href="#models">Models</a> ·
  <a href="#predictions">Predictions</a> ·
  <a href="#evaluation">Evaluation</a> ·
  <a href="#build-and-test">Build and test</a> ·
  <a href="apps/README.md">Workflows</a> ·
  <a href="https://github.com/amupouya/didpix-py">Python</a>
</p>

DidPix helps you inspect and transform computer vision data while keeping track of
what changed. Clip a batch of boxes and measure how much remains visible, trace
holes in a mask, or associate observations across calibrated sensors. Each
component can be used from C++ on its own.

**Development snapshot.** The C++ API can change. Python packaging lives in
[didpix-py](https://github.com/amupouya/didpix-py) and has no release yet.

## Quickstart

With CMake 3.25 or newer and a C++20 compiler, build the box operations and
their prerequisites from the repository root. This selection needs no OpenCV,
GEOS or test framework.

```sh
cmake -S . -B build/boxes -DDIDPIX_COMPONENTS=geo.boxes -DDIDPIX_BUILD_TESTS=OFF
cmake --build build/boxes --config Release
```

### Clip a box

For a standalone example, put the DidPix checkout in a directory named
`didpix` beside these two files in a new project. Use a real checkout here. The source
checks reject symbolic links that resolve outside the component directory.

**main.cpp**

```cpp
#include <didpix/geo/boxes.hpp>
#include <iostream>

int main() {
    using didpix::geo::XYXY;
    const XYXY object{-2, 1, 6, 5};
    const XYXY image{0, 0, 10, 10};
    const auto visible = didpix::geo::clip(object, image);
    if (visible.box) {
        const auto& b = *visible.box;
        std::cout << b.x1 << ' ' << b.y1 << ' ' << b.x2 << ' ' << b.y2
                  << "  visibility=" << visible.visibility << '\n';
    }
}
```

**CMakeLists.txt**

```cmake
cmake_minimum_required(VERSION 3.25)
project(clip_example LANGUAGES CXX)
set(DIDPIX_COMPONENTS geo.boxes CACHE STRING "")
set(DIDPIX_BUILD_TESTS OFF CACHE BOOL "")
add_subdirectory(didpix)
add_executable(clip_example main.cpp)
target_link_libraries(clip_example PRIVATE didpix::geo.boxes)
```

From the example project directory, run the following with a single-configuration generator.

```sh
cmake -S . -B build
cmake --build build
./build/clip_example
```

Expected output is `0 1 6 5  visibility=0.75`. The intersection covers 24 of
the original 32 square units. A box that only touches the boundary has no
visible rectangle. For multiple objects, the [batch overload](modules/geo/include/didpix/geo/boxes.hpp)
writes one result per input into a caller-provided span.

## Modules

Follow a module link to browse its public C++ headers.

| Module | Operations available today |
| --- | --- |
| [buf](modules/buf/include/didpix/buf.hpp) | Check buffer sizes, strides, borrowed views and overlap. |
| [io](modules/io/include/didpix/io) | Read byte ranges, stream chunks and write files atomically. |
| [tensor](modules/tensor/include/didpix/tensor) | Slice views, convert types, quantize, transfer and compare arrays. |
| [geo](modules/geo/include/didpix/geo) | Transform coordinates, clip boxes and polygons, project points and query 3D geometry. |
| [mask](modules/mask/include/didpix/mask) | Work with dense masks, runs and tiles, edit regions and measure connected components. |
| [raster](modules/raster/include/didpix/raster) | Fill polygons, recover contours and measure conversion loss. |
| [img](modules/img/include/didpix/img) | Convert color, warp and filter images, measure quality and prepare tensors. |
| [scene](modules/scene/include/didpix/scene) | Align sensor timestamps and handle calibration, depth, point clouds, meshes and volumes. |
| [ann](modules/ann/include/didpix/ann) | Define label schemas, attach shapes, track objects and manage proposals, reviews and revisions. |
| [media](modules/media/include/didpix/media) | Inspect encoded streams, decode regions and frames, and exchange typed arrays and 3D observations. |
| [data](modules/data/include/didpix/data) | Page immutable snapshots, filter and group samples, trace origins, validate splits, summarize slices and preview reversible changes. |
| [fmt](modules/fmt/include/didpix/fmt) | Read dataset labels, resolve identities, inspect conversion losses and write a checked selection. |
| [pipe](modules/pipe/include/didpix/pipe) | Prepare typed graphs, replay augmentation choices, map labels, capture intermediates and deliver ordered batches. |
| [model](modules/model/include/didpix/model) | Inspect ONNX models offline, check input conventions and run bounded batches on CPU or NVIDIA GPUs. |
| [predict](modules/predict/include/didpix/predict) | Interpret model heads, restore coordinates, merge detections and prepare traceable suggestions. |
| [eval](modules/eval/include/didpix/eval) | Score saved predictions, trace errors to objects and compare model or label versions. |

Fourteen workflows expose standalone C++ APIs. [Explorer](apps/README.md#explorer)
browses versioned datasets. [Doctor](apps/README.md#doctor) checks data quality,
compares reports and previews repairs. [Converter](apps/README.md#converter)
previews COCO Instances losses, stages YOLO detection labels and checks
reopened coordinates in original pixels. [Splitter](apps/README.md#splitter)
assigns whole groups to reproducible partitions and reports class balance,
holdout conflicts and leakage risks. [Cleaner](apps/README.md#cleaner)
checks duplicates, previews reversible quarantine and verifies corrected
images against their transformed labels. [Annotator](apps/README.md#annotator)
previews offline edits to images, video tracks and 3D scenes with grouped undo
and recoverable drafts. [Review](apps/README.md#review) selects samples for
inspection, preserves independent opinions and traces corrections to their
source evidence. [Evaluator](apps/README.md#evaluator) scores saved predictions,
links errors to source objects and separates model changes from label corrections.
[Playground](apps/README.md#playground) compares image previews with full replay,
traces annotation changes and inspects registered sensor data.
[Augmentor](apps/README.md#augmentor) replays sampled transformations and
identifies which source objects disappear under a given visibility rule.
[Pipeline Debugger](apps/README.md#pipeline-debugger) traces recorded changes,
compares branches and replays the upstream steps for a selected output.
[PixelProbe](apps/README.md#pixelprobe) estimates preprocessing from calibrated
inputs and checks future captures against a versioned reference.
[Model Inspector](apps/README.md#model-inspector) reads ONNX graphs offline,
checks runtime and adapter requirements and supports explicit trial runs.
[Inference Playground](apps/README.md#inference-playground) runs prepared detectors,
compares the same frames and delivers versioned suggestions for review.

The C++ library requires no project database. Applications decide how to save
drafts, persist revisions and recover work across sessions.

## Media profiles

Select a family with `DIDPIX_COMPONENTS` and link its target, such as
`didpix::media.tiff`. Each family has a [public header](modules/media/include/didpix/media)
and [standalone C++ tests](modules/media/tests). Codec types stay private.

| Family | Supported operations |
| --- | --- |
| `probe` | Read up to 512 bytes, distinguish signatures from suffix hints and query format capabilities. A ZIP signature alone cannot establish NPZ. |
| `meta` | Read EXIF orientation and locate color profiles, text and metadata payloads without decoding pixels. |
| `image` | Read and write PNG, JPEG and static WebP. Preserve stored orientation. JPEG encoding requires an explicit lossy choice. |
| `tiff` | Read intersecting strips or tiles from a selected TIFF or BigTIFF page. Write stacks of gray, RGB or straight-alpha RGBA pages in uint8, uint16 or float32. |
| `array` | Read and write numeric NPY, flat NPZ and raw arrays with explicit shape, dtype, order and endianness. Object arrays are rejected. |
| `time`, `seq` | Seek by presentation time and load image sequences on demand, retaining duplicate requests and missing or corrupt frame positions. |
| `video` | Read FFmpeg video streams, seek to a presentation timestamp and export RGB8 clips as lossless FFV1 in Matroska with explicit millisecond timestamps. |
| `live` | Capture from a device or RTSP feed with cancellation, a bounded queue and dropped-frame counts. Device support depends on the platform and FFmpeg build. |
| `cloud` | Stream scalar PLY and typed PCD fields in batches. Read LAS/LAZ point formats 0–3 and 6–8. Write LAS 1.2 format 3 with explicit quantization. |
| `mesh` | Read and write static triangle groups in PLY, OBJ and glTF/GLB. Bake node transforms, keep normals and UVs, and handle sidecars explicitly. glTF supports embedded PNG and JPEG base color textures. |
| `depth`, `volume` | Import depth planes and exchange RGB-D, disparity or voxel data through named NPZ arrays. Preserve units, source IDs, grid transforms and separate known and occupied regions. |

For a large raster, keep one reader open and request only the window you need.

```cpp
#include <didpix/media/tiff.hpp>

didpix::media::Region top_left(didpix::io::Reader source) {
    didpix::media::Tiff image(source);
    // Page zero, a 64 by 64 window, up to 8 MiB for one decoded block.
    return image.read(0, {0, 0, 64, 64}, 8u << 20);
}
```

The window must fit inside the page. A memory-backed reader borrows its input.
Keep the source bytes alive until the handle is destroyed. `media::Limits`
bounds logical buffers, records and inspected headers. Backend scratch space
and allocations internal to a codec are separate. A recognized container can
still carry an unsupported encoding.

## Dataset formats

Select a CMake target such as `didpix::fmt.yolo_txt` for standalone label rows
or `didpix::fmt.yolo` for dataset manifests and class mappings. Each family
has a [public header](modules/fmt/include/didpix/fmt) and
[independent C++ tests](modules/fmt/tests).

| Target suffix | Scope |
| --- | --- |
| `profile`, `layout`, `ids`, `loss` | Compare format evidence, resolve logical files and scoped IDs, and check field-level decisions against exact revisions. |
| `rle`, `record` | COCO and CVAT mask counts, TFRecord checksums, indexing and compressed shards. |
| `yolo_txt`, `yolo`, `coco`, `voc` | Normalized rows, YOLO datasets, COCO annotations and results, and Pascal VOC XML, splits and palette references. |
| `labelme`, `cvat`, `oid` | LabelMe shapes, CVAT XML 1.1 images and tracks, and Open Images V7 tables. |
| `tf`, `custom` | TensorFlow Example and SequenceExample features, and typed CSV, TSV, JSON and JSON Lines mappings. |
| `kitti`, `nus`, `openlabel` | KITTI object and tracking records, nuScenes v1.0 tables and ASAM OpenLABEL 1.0.0 documents. |

Choose a profile explicitly when the same bytes admit multiple interpretations.
The adapters keep media references separate from decoding. A caller supplies
pixel data, point labels or source timestamps when those facts are needed.
The [COCO to YOLO example](tests/fmt/coco_yolo.cpp) shows how to preserve a
sparse class ID, check the export and compare the result in pixels.

## Pipelines

Select `-DDIDPIX_COMPONENTS=pipe` to build all eleven families or select a
single component such as `pipe.graph`. A graph can be validated without image
codecs, OpenCV or a model runtime.

| Task | C++ targets |
| --- | --- |
| Check ports, bypasses and branches, then plan buffer lifetimes and preview regions | `didpix::pipe.graph`, `didpix::pipe.plan` |
| Draw parameters per sample or synchronized group and seal them for replay | `didpix::pipe.sample`, `didpix::pipe.replay` |
| Track coordinates, apply 2D and 3D operations and measure transformed labels | `didpix::pipe.map`, `didpix::pipe.image`, `didpix::pipe.spatial`, `didpix::pipe.labels` |
| Capture evidence, execute a prepared plan and deliver results in order | `didpix::pipe.trace`, `didpix::pipe.run`, `didpix::pipe.batch` |

The [crop example](modules/pipe/tests/run_image.cpp) replays a 30 × 120 window
on a 100 × 120 image. Four of twelve boxes fall below 70% visibility. Lowering
the threshold to 40% drops only the last two. The second decision uses the
stored measurements and leaves the cropped pixels untouched.

Use `Runner::resolve` once for a fresh variation. `Runner::run` consumes the
recorded values without sampling. Exact replay checks the supplied input,
calibration, operation and settings revisions. Callers must version their
settings when a kernel or coordinate convention changes. Matching revisions
do not guarantee bitwise equality across backends.

[Batch execution](modules/pipe/include/didpix/pipe/batch.hpp) defaults to
one worker and offline delivery. A slow sink holds its slot. For a live burst,
choose which end to drop when the queue or byte budget fills. Receipts retain
the submitted ID and time. The logical byte budget covers planned storage,
identity copies and trace data. Account separately for provider allocations
and outputs retained beyond the callback.

## Models

Start with [offline inspection](modules/model/tests/inspect.cpp). The
`didpix::model.inspect` target reads ONNX metadata and tensor declarations
without loading an execution provider. The example below resolves a symbolic
batch dimension named `N` for storage estimates.

```cpp
#include <didpix/model/inspect.hpp>

namespace dp = didpix;

dp::model::Report inspect_file(const std::filesystem::path &path) {
    dp::model::Artifact file{dp::io::Reader{dp::io::File{path}}};
    dp::model::Graph graph{file};
    return dp::model::inspect(graph, {{"N", 3}});
}
```

| Task | C++ targets |
| --- | --- |
| Describe named inputs, dimensions and external resources | `didpix::model.signature`, `didpix::model.meta` |
| Read the main graph, estimate payload sizes and check conventions | `didpix::model.graph`, `didpix::model.inspect`, `didpix::model.compat` |
| Compile for a selected device and reuse one worker | `didpix::model.backend`, `didpix::model.session` |
| Bind compact views, request raw outputs and split aligned rows | `didpix::model.bind`, `didpix::model.run`, `didpix::model.batch` |
| Allocate GPU buffers and keep intermediate results on the device | `didpix::tensor.cuda`, `didpix::model.cuda` (optional) |

The [CPU example](modules/model/tests/run.cpp) uses ONNX Runtime. Provide an
explicit role for each output, such as `raw`, and supply external weights by
name. The loader never downloads weights. Use trusted model files. The reader
defaults to 256 MiB for the model file. Weight counts include dense initializers
and memory estimates cover logical tensor bytes only. The runtime has its own
workspace and may allocate additional memory.

The CPU adapter accepts numeric and Boolean tensors with known rank. Its
preflight profile covers ONNX IR through 10, the default opset through 22 and
`ai.onnx.ml` through 5. The runtime verifies operator support at compilation.
Nested graphs, sparse initializers and local functions are flagged during
inspection and excluded from execution. Supply exact extents for data-dependent
outputs. [Batch execution](modules/model/tests/batch.cpp) slices the leading
axis of named inputs and reuses shared tensors. Image preprocessing belongs to
`pipe`. Decoding detections and assigning classes belong to `predict`.

### Optional NVIDIA execution

Select CUDA explicitly when creating a worker. For a graph with embedded
weights and known output roles, the same [host inputs](modules/model/tests/run_cuda.cpp)
work with both providers.

```cpp
#include <didpix/model/run.hpp>
#include <stdexcept>

namespace dp = didpix;

dp::model::Session cuda_worker(const dp::model::Graph &graph,
                               const dp::model::Artifact &file,
                               const dp::model::Properties &roles) {
    auto backend = dp::model::onnx_cuda(
        {.device = 0, .arena_bytes = 512u << 20, .io_bytes = 64u << 20});
    if (!backend) {
        throw std::runtime_error("DidPix was built without CUDA");
    }
    return dp::model::Session(*backend, graph, file, roles);
}
```

Reuse the worker across calls to `model::run` or `model::batch`. Selecting an
unavailable device raises an error. Session creation fails if the graph needs
CPU fallback. Choose `onnx_cpu()` explicitly to run such a model.

- `io_bytes` bounds all inputs and requested outputs together per call.
  [Batch execution](modules/model/tests/batch_cuda.cpp) counts shared inputs
  once per call and reduces the row count before dispatch when needed.
- `arena_bytes` limits the [ONNX Runtime device arena](https://onnxruntime.ai/docs/execution-providers/CUDA-ExecutionProvider.html#gpu_mem_limit).
  Allow extra memory for the CUDA context, workspaces and caller buffers.
- To [chain calls on one GPU](modules/model/tests/cuda.cpp), allocate buffers
  with `tensor::CudaPool` and pass named inputs and outputs to `model::run_device`.
  Supply exact output shapes. Row views share storage. Intermediate tensors
  can feed the next call without a round trip through host memory.

## Predictions

Use [contract](modules/predict/tests/contract.cpp) to pin roles and axis
labels before inference. [Score](modules/predict/tests/score.cpp) maps model
channels to a versioned annotation schema. Set the activation and thresholds
explicitly. An excluded background channel still participates in softmax.

| Input | Component and behavior |
| --- | --- |
| Class scores | [classify](modules/predict/tests/classify.cpp) keeps source IDs and selects one or more labels per sample, point or voxel. |
| Prepared detector | [run](modules/predict/tests/run.cpp) packs RGB or other declared pixels, binds a single image input, executes one selected session and restores standard or rotated detections to source coordinates. Ranking is per channel, including many-to-one class maps. |
| Decoded box coordinates | [detect](modules/predict/tests/detect.cpp) reads corners, origin and size, center and size, or oriented rectangles. [batch](modules/predict/tests/batch.cpp) consumes a named host result in either axis order. |
| Cropped or tiled images | [map](modules/predict/tests/map.cpp) clips against each stage's real support. [nms](modules/predict/tests/nms.cpp) records suppressed and limited indices separately. |
| Segmentation | [segment](modules/predict/tests/segment.cpp) thresholds planes or volumes, combines prototype channels and samples a source window into sparse runs. |
| Spatial outputs | [spatial](modules/predict/tests/spatial.cpp) handles skeletons, cuboids and depth with explicit frames, units and validity. |
| Interactive assistance | [prompt](modules/predict/tests/prompt.cpp) prepares supported guidance and reuses a versioned embedding. [proposal](modules/predict/tests/proposal.cpp) filters stale or previously rejected suggestions. |

The box decoder expects coordinates already decoded by the model or an
adapter. Tokenization and model-specific prompt encoding belong to the
adapter. Host decoding works with results from either execution provider.
A device-resident result needs an explicit download before host processing.
No prediction modifies a human annotation.

## Evaluation

Evaluate saved predictions without loading a model. Each object has a
sample ID and an object ID. Store a separate sample roster to include empty
frames. The example uses continuous box coordinates and a score-ordered
matching protocol. The similarity callback receives original row indices.

```cpp
#include <didpix/eval/curve.hpp>
#include <didpix/eval/overlap.hpp>
#include <array>

namespace ev = didpix::eval;

ev::Grid box_report() {
    std::array predictions{ev::Prediction{{4, 17}, 2, 0.9}};
    std::array references{ev::Truth{{4, 5}, 2}};
    std::array boxes{didpix::geo::XYXY{0, 0, 6, 10}};
    std::array truth{didpix::geo::XYXY{0, 0, 10, 10}};
    auto overlap = [&](std::size_t i, std::size_t j) {
        return ev::similarity(boxes[i], truth[j], references[j].use);
    };
    // IoU 0.6 gives one hit at 0.5 and one miss plus one extra at 0.75.
    return ev::evaluate(predictions, references, overlap, std::array{0.5, 0.75});
}
```

| Question | Native API |
| --- | --- |
| Which objects matched? | [match](modules/eval/tests/match.cpp) ranks by confidence, applies per-sample class limits, prioritizes regular references and exposes exclusions. [overlap](modules/eval/tests/overlap.cpp) covers planar regions, 3D volumes and bird's-eye projections. |
| How accurate are the predictions? | [metric](modules/eval/tests/metric.cpp) reports precision, recall, F1 and IoU with reasons for undefined values. [curve](modules/eval/tests/curve.cpp) computes per-class AP and mAP across overlap thresholds. |
| Which classes or regions are confused? | [confusion](modules/eval/tests/confusion.cpp) counts aligned sample, pixel, point or voxel labels. [segment](modules/eval/tests/segment.cpp) scores sparse masks with optional void regions. |
| What changed in space or time? | [depth](modules/eval/tests/depth.cpp) reports metric errors and coverage. [pose](modules/eval/tests/pose.cpp) scores landmarks and rigid transformations. [track](modules/eval/tests/track.cpp) counts identity switches, fragmentation and tracking errors. |
| Which threshold should be frozen? | [threshold](modules/eval/tests/threshold.cpp) computes calibration and selective risk. Cost-based selection requires a validation split. |
| Where did a regression occur? | [slice](modules/eval/tests/slice.cpp) returns event indices for a source, scene, class or size range. [compare](modules/eval/tests/compare.cpp) holds the sample roster and protocol fixed and changes one version at a time. |

The default matching rule is greedy in descending score order, with input
order breaking ties. A score or overlap equal to the threshold qualifies.
Ignored references absorb one detection, crowds can absorb several. AP uses
the interpolated precision envelope at all recall changes or 101 recall
positions. Classes without positive references are excluded from mAP.
These are explicit DidPix protocols. Compatibility with an external benchmark
requires separate validation against its reference evaluator.

Build the evaluation families alone with `-DDIDPIX_COMPONENTS=eval`.
The core metrics, matching and curves also build separately without a
geometry backend, for example with `-DDIDPIX_COMPONENTS=eval.curve`.

## Build and test

For the full build, install the OpenCV 4 C++ development files for `core` and
`imgproc`. If CMake cannot find them, pass `-DOpenCV_DIR=/path/to/opencv4`
to the configure command, pointing to the directory containing `OpenCVConfig.cmake`.

Model inspection uses OpenSSL Crypto, Protobuf with `protoc` and the pinned
[ONNX 1.19.1 schema](https://raw.githubusercontent.com/onnx/onnx/v1.19.1/onnx/onnx.proto).
Place the schema at `<prefix>/include/onnx.proto` or set `DIDPIX_ONNX_PROTO`.
For CPU inference, unpack the [ONNX Runtime C++ SDK](https://github.com/microsoft/onnxruntime/releases/tag/v1.23.2)
under the same prefix with `include` and `lib` directories. Pass
`-DDIDPIX_MODEL_ROOT=<prefix>` (default `$VIRTUAL_ENV/opt/model`). Set
`-DDIDPIX_WITH_ORT=OFF` for a build with only caller-supplied backends.
Selecting `model.signature` or `model.bind` requires none of these SDKs.

CUDA is off by default. For the Linux GPU build, keep the schema above and
set `ORT_GPU` to the unpacked GPU SDK directory. The configuration tested here
uses ONNX Runtime 1.23.2, CUDA 12.8 and cuDNN 9. Make the CUDA and cuDNN shared
libraries available to the loader before running tests.

```sh
cmake -S . -B build/cuda/gpu -DDIDPIX_COMPONENTS='model;tensor.cuda' \
  -DDIDPIX_WITH_CUDA=ON -DDIDPIX_BUILD_TESTS=ON \
  -DDIDPIX_ORT_INCLUDE="$ORT_GPU/include" \
  -DDIDPIX_ORT_LIBRARY="$ORT_GPU/lib/libonnxruntime.so"
cmake --build build/cuda/gpu --parallel 1
ctest --test-dir build/cuda/gpu --output-on-failure -j1
```

CMake discovers the CUDA Toolkit by default. For NVIDIA CUDA 12 wheels on
Linux, pass `-DDIDPIX_NVIDIA_ROOT="$NVIDIA"` where `NVIDIA` points to the
`site-packages/nvidia` directory containing `cuda_runtime` and `cuda_nvcc`.
Include the wheel library directories in the loader search path, for example
`export LD_LIBRARY_PATH="$(printf '%s:' "$NVIDIA"/*/lib)$ORT_GPU/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"`.

The full build also needs the media development libraries below. Install shared
libraries and headers under a prefix and pass `-DDIDPIX_MEDIA_ROOT=/path/to/sdk`
if they are outside the system search path. With an active virtual environment
the default prefix is `$VIRTUAL_ENV/opt/media`. Selecting only `media.probe`,
`media.meta` or `media.time` requires no codec installation.

Format adapters discover their private dependencies under `DIDPIX_FMT_ROOT`
(default `$VIRTUAL_ENV/opt/fmt`) or the usual CMake search paths. The full
build and `fmt.openlabel` need the pinned
[OpenLABEL schema](https://raw.githubusercontent.com/Vicomtech/video-content-description-VCD/b5111f580cdcc069019ffcb2b6c7d5c870034de2/schema/openlabel_json_schema-v1.0.0.json)
at `share/openlabel/openlabel_json_schema-v1.0.0.json` under that prefix,
or an absolute path supplied via `-DDIDPIX_FMT_OPENLABEL_SCHEMA=...`.
CMake checks the file digest and generates the schema source in the build tree.
Validation runs offline.

```sh
cmake --preset debug
cmake --build --preset debug --parallel 3
ctest --preset debug
cmake --build --preset headers
```

The headers preset checks that public headers compile in isolation. To run
just one family or the architecture checks, filter by CTest label.

```sh
ctest --preset debug -L '^geo[.]boxes$'
ctest --preset debug -L '^media[.]'
ctest --preset debug -L '^fmt[.]'
ctest --preset debug -L '^architecture$'
```

| Dependency | Used by | How CMake obtains it |
| --- | --- | --- |
| [OpenCV](https://github.com/opencv/opencv) 4 | Image kernels | Installed development package |
| [GEOS](https://github.com/libgeos/geos) 3.13+ | Polygon operations | Installed package or pinned 3.13.1 source |
| [wide-integer](https://github.com/ckormanyos/wide-integer) | Robust geometry predicates | Pinned source revision |
| libspng 0.7.4, libjpeg-turbo 3.2.2, libwebp 1.6.0 | Still images | Installed development packages |
| libtiff 4.7.2, libzip 1.12.1 | TIFF pages and NPZ archives | Installed development packages |
| FFmpeg 7.1.1 | Video and live capture | avformat, avcodec, avutil, swscale and avdevice for live inputs |
| LASzip 3.4.3, Assimp 6.0.6 | Point clouds and meshes | Installed development packages |
| CRC32C 1.1.2, zlib 1.3.2 | TFRecord framing | Installed development packages |
| LibYAML 0.2.7, libxml2 2.14+ | YOLO manifests, VOC and CVAT XML | Installed development packages |
| RapidJSON, simdutf 9.6.0, libcsv 3.0.3 | JSON, LabelMe base64 and delimited tables | RapidJSON headers and installed development packages |
| Protobuf 6.31.1 | TensorFlow features | CMake package with protobuf-lite |
| Valijson 1.0.5 | OpenLABEL Draft 7 validation | Headers and pinned schema above |
| [GoogleTest](https://github.com/google/googletest) | Correctness tests | Installed package or pinned 1.17.0 source |

Media versions above identify the tested configuration. The video tests use
FFV1, Matroska and YUV4MPEG. Live tests use the local lavfi test source and
require no camera or network service.

The first full configure may need network access. For an optimized build
without tests, use `cmake --preset release` and `cmake --build --preset release`.
To limit a build, pass a quoted list such as
`-DDIDPIX_COMPONENTS="geo.boxes;mask.runs"` in a separate build directory.
CMake adds the required providers.

See [Native benchmarks](benches/README.md) for per-file scenario timings,
isolated workloads and paired comparisons. The [mask and sensor report](docs/benchmarks.md)
includes timings, input sizes and measurement limits.

## Contributing

Start with the owning module's public header and its tests. Include a small
reproducible input, the expected result and the component name in a bug report.
For changes, add a focused test with an independently known answer and run
the affected family and architecture checks. Keep generated files under `build/`.

Use descriptive names for domain objects and keep each function focused on one
operation. Document public contracts with `///`, including units, ownership,
limits and loss of information where relevant. Use `//` inside implementations to
explain invariants or non-obvious decisions. Keep test cases focused on observable
behavior.

Check the C++ layout with clang-format 23 from the repository root.

```sh
git ls-files -z -- '*.cpp' '*.hpp' | xargs -0 clang-format --dry-run --Werror
```

## License

DidPix is distributed under the [MIT License](LICENSE).
Third-party dependencies retain their respective licenses.
