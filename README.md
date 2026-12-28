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
| [data](modules/data/include/didpix/data) | Page immutable snapshots, filter and group samples, trace origins, validate splits, summarize slices and preview reversible changes. |

The remaining [module directories](modules) declare dependencies for future
media, format, storage, pipeline, model, prediction and evaluation
work. The [apps](apps/README.md) directory describes how tools will combine
these modules. There are no runnable apps in this snapshot.

## Build and test

For the full build, install the OpenCV 4 C++ development files for `core` and
`imgproc`. If CMake cannot find them, pass `-DOpenCV_DIR=/path/to/opencv4`
to the configure command, pointing to the directory containing `OpenCVConfig.cmake`.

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
ctest --preset debug -L '^architecture$'
```

| Dependency | Used by | How CMake obtains it |
| --- | --- | --- |
| [OpenCV](https://github.com/opencv/opencv) 4 | Image kernels | Installed development package |
| [GEOS](https://github.com/libgeos/geos) 3.13+ | Polygon operations | Installed package or pinned 3.13.1 source |
| [wide-integer](https://github.com/ckormanyos/wide-integer) | Robust geometry predicates | Pinned source revision |
| [GoogleTest](https://github.com/google/googletest) | Correctness tests | Installed package or pinned 1.17.0 source |

The first full configure may need network access. For an optimized build
without tests, use `cmake --preset release` and `cmake --build --preset release`.
To limit a build, pass a quoted list such as
`-DDIDPIX_COMPONENTS="geo.boxes;mask.runs"` in a separate build directory.
CMake adds the required providers.

## Contributing

Start with the owning module's public header and its tests. Include a small
reproducible input, the expected result and the component name in a bug report.
For changes, add a focused test with an independently known answer and run
the affected family and architecture checks. Keep generated files under `build/`.

## License

DidPix is distributed under the [MIT License](LICENSE).
Third-party dependencies retain their respective licenses.
