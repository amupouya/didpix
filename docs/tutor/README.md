# Learn DidPix

[Install](install.md) · [CMake targets](components.md) · [Home](../../README.md) · [Benchmarks](../benchmarks/README.md) · [C++ workflows](../../apps/README.md)

Start with one target. The first example requires only CMake and a C++20
compiler. Each subsequent lesson names the component to link. The library
processes data in memory. Your application chooses files, retains results
and decides when to publish changes.

| Lesson | Build or investigate |
|:---|:---|
| 01 · [First program](start.md) | Clip a rectangle and verify its retained area. |
| 02 · [Storage and tensors](storage.md) | Borrow padded rows, compare buffers, quantize and read bounded windows. |
| 03 · [Masks and geometry](masks.md) | Rasterize a polygon, partition its runs and crop across tile seams. |
| 04 · [Images and sensors](images.md) | Select channels, scale a batch and project millimeter measurements into pixels. |
| 05 · [Media and formats](media.md) | Read TIFF windows, choose codecs and understand label formats. |
| 06 · [Annotations and datasets](datasets.md) | Decode YOLO boxes, preview a policy and tell a rename from a pixel change. |
| 07 · [Pipelines](pipelines.md) | Record transformations, replay decisions and limit in-flight work. |
| 08 · [Models](models.md) | Inspect ONNX inputs and choose CPU or CUDA execution. |
| 09 · [Predictions](predictions.md) | Match output ports, restore coordinates and handle proposals. |
| 10 · [Evaluation](evaluation.md) | Score saved boxes and trace a change in measured accuracy. |
| 11 · [Workflows](workflows.md) | Compose the 16 available application libraries without coupling them. |

## Run the examples

Use the CMake project from [lesson 01](start.md). For each standalone example
replace its `main.cpp`, update `DIDPIX_COMPONENTS` to the listed semicolon-separated
names, and link each name with a `didpix::` prefix. Use a fresh build directory
when changing the component list. Functions without a `main` illustrate integration
with a caller that owns the input. See [build options](build.md) for codec and
runtime dependencies.

## Find a contract

The [component catalog](modules.md) links to the public headers. Follow a
[benchmark report](../benchmarks/README.md) to the corresponding workload and
correctness test. Each test shows the expected result, including failure cases.
