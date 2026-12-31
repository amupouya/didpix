<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/banner-dark.svg">
    <img src="assets/banner-light.svg" alt="DidPix" width="520">
  </picture>
</p>

<h1 align="center">DidPix</h1>
<p align="center">C++ tools for computer vision data, from pixel buffers to 3D annotations.</p>
<p align="center">
  <a href="https://github.com/amupouya/didpix/tree/main"><img alt="Status: dev" src="https://img.shields.io/badge/status-dev-00a880"></a>
  <a href="https://github.com/amupouya/didpix/actions/workflows/native.yml"><img alt="Portable build and tests" src="https://github.com/amupouya/didpix/actions/workflows/native.yml/badge.svg?branch=main"></a>
  <img alt="C++20" src="https://img.shields.io/badge/C%2B%2B-20-2867ac">
  <a href="CMakeLists.txt"><img alt="CMake 3.25 or newer" src="https://img.shields.io/badge/CMake-3.25%2B-45556c"></a>
  <a href="LICENSE"><img alt="MIT license" src="https://img.shields.io/badge/license-MIT-00a880"></a>
</p>

<p align="center">
  <a href="docs/tutor/install.md">Installation</a> ·
  <a href="docs/tutor/README.md">Tutorial</a> ·
  <a href="docs/tutor/modules.md">Modules</a> ·
  <a href="apps/README.md">Workflows</a> ·
  <a href="docs/benchmarks/README.md">Benchmarks</a> ·
  <a href="val/README.md">Validation</a> ·
  <a href="CONTRIBUTING.md">Contributing</a>
</p>

DidPix is a modular C++20 library for preparing vision datasets, inspecting
models and evaluating predictions. Link one operation or compose a workflow
from **16 modules** and **16 application libraries**. Your program controls
storage, display and publication.

## Install

Start with CMake 3.25+ and a C++20 compiler. The portable preset builds 27
targets for buffers, I/O, tensors, geometry and masks without external SDKs.
CI checks this preset on Linux, macOS and Windows.

```sh
git clone https://github.com/amupouya/didpix.git
cd didpix
cmake --preset portable
cmake --build --preset portable --parallel 2
cmake --install build/portable --config Release --prefix build/sdk
```

[Run the example](docs/tutor/install.md) or [select more components](docs/tutor/components.md).
Image processing, codecs, ONNX Runtime, CUDA and the app libraries have
[separate build options](docs/tutor/build.md).

## Quickstart

Pass the absolute SDK prefix to CMake using `CMAKE_PREFIX_PATH`.
In your [CMake project](examples/clip/CMakeLists.txt), request the component
you use.

```cmake
find_package(DidPix CONFIG REQUIRED COMPONENTS geo.boxes)
add_executable(clip main.cpp)
target_link_libraries(clip PRIVATE didpix::geo.boxes)
```

Clip a box to an image and measure how much of the original box remains.

```cpp
#include <didpix/geo/boxes.hpp>

int main() {
    const didpix::geo::XYXY box{-2, 1, 6, 5};
    const didpix::geo::XYXY image{0, 0, 10, 10};
    const auto result = didpix::geo::clip(box, image);
    return result.box && result.visibility == 0.75 ? 0 : 1;
}
```

The [standalone example](examples/clip/main.cpp) prints **Visible fraction: 0.75**.
See [the first lesson](docs/tutor/start.md) for the calculation.

## Explore

| Goal | Start here |
|:---|:---|
| Work with pixels, tensors and 3D data | [Storage](docs/tutor/storage.md) · [Masks](docs/tutor/masks.md) · [Images and sensors](docs/tutor/images.md) |
| Prepare training data | [Media](docs/tutor/media.md) · [Annotations](docs/tutor/datasets.md) · [Pipelines](docs/tutor/pipelines.md) |
| Run a model and investigate errors | [ONNX and CUDA](docs/tutor/models.md) · [Predictions](docs/tutor/predictions.md) · [Evaluation](docs/tutor/evaluation.md) |
| Review model suggestions | [AutoLabel](apps/README.md#autolabel) · [Batch and interactive review](docs/tutor/workflows.md#review-model-suggestions) |
| Verify a workload | [Build and test](docs/tutor/build.md) · [Measurements](docs/benchmarks/README.md) · [Run locally](benches/README.md) |

## Contributing

[Report an issue](https://github.com/amupouya/didpix/issues/new/choose) or
[propose a change](CONTRIBUTING.md). Include the component, a small input
and the result you expect. Use [private reporting](SECURITY.md) for security issues.

## License

[MIT](LICENSE) · [Third-party notices](THIRD_PARTY.md)
