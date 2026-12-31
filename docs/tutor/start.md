# Clip a box in C++

[Install](install.md) · [CMake targets](components.md) · [Tutorial](README.md) · [Benchmark reports](../benchmarks/README.md)

With CMake 3.25 or newer and a C++20 compiler, build the box operations and
their prerequisites from the repository root. This selection needs no OpenCV,
GEOS or test framework.

```sh
cmake -S . -B build/boxes -DDIDPIX_COMPONENTS=geo.boxes -DDIDPIX_BUILD_TESTS=OFF
cmake --build build/boxes --config Release
```

## Run the example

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
visible rectangle. For multiple objects, the [batch overload](../../modules/geo/include/didpix/geo/boxes.hpp)
writes one result per input into a caller-provided span.
