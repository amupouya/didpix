# Install DidPix for C++

[Home](../../README.md) · [First program](start.md) · [All dependencies](build.md) · [Component catalog](components.md)

Use a C++20 compiler and CMake 3.25 or newer. The portable preset builds 27
static libraries for buffers, byte I/O, tensors, masks and selected geometry.
It needs no separate SDK, model weights, Python interpreter or administrator
access. For image codecs, inference or application libraries, choose a
[custom build](#choose-components).

## Install and try it

In a terminal with Git, CMake and your compiler on the path, run these
commands one line at a time. Use a POSIX shell or Visual Studio Developer PowerShell
on Windows. Paths below are relative to the checkout.

```sh
git clone https://github.com/amupouya/didpix.git
cd didpix
cmake --preset portable
cmake --build --preset portable --parallel 2
cmake --install build/portable --config Release --prefix build/sdk
cmake -S examples/clip -B build/example -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$PWD/build/sdk"
cmake --build build/example --config Release
ctest --test-dir build/example -C Release --output-on-failure -V
```

Look for **Visible fraction: 0.75** and one passing test. The example uses
only the installed headers and static libraries. You can move the SDK as a
unit. For a permanent install outside the checkout, replace `build/sdk` with
a directory you own. Point `CMAKE_PREFIX_PATH` at that absolute directory
when configuring a consumer. This also handles platforms using `lib64`.

## Use it in your project

Save [main.cpp](../../examples/clip/main.cpp) and this CMakeLists.txt in a
new directory. CMake propagates the include path, language level and required
libraries through the target.

```cmake
cmake_minimum_required(VERSION 3.25)
project(clip LANGUAGES CXX)
find_package(DidPix CONFIG REQUIRED COMPONENTS geo.boxes)
add_executable(clip main.cpp)
target_link_libraries(clip PRIVATE didpix::geo.boxes)
```

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="/absolute/path/to/sdk"
cmake --build build --config Release
```

For multiple targets, request their exact names and link the selected list.

```cmake
find_package(DidPix CONFIG REQUIRED COMPONENTS geo.boxes tensor.view io.reader)
target_link_libraries(clip PRIVATE ${DidPix_LIBS})
```

`DidPix_AVAILABLE_COMPONENTS` lists the installed targets. A required missing
component fails configuration. For optional features, use
`OPTIONAL_COMPONENTS` and check `DidPix_<name>_FOUND`. Omitting the component
list resolves every installed target, including external dependencies.

## Choose components

The source build accepts a semicolon-separated selection. It builds provider
libraries automatically. Domain shortcuts such as `geo` select the entire
domain at build time. For installed consumers use individual names from the
[catalog](components.md).

| Goal | Value of `DIDPIX_COMPONENTS` | Additional setup |
| --- | --- | --- |
| Minimal box operations | `geo.boxes` | None |
| Read YOLO text and clip boxes | `fmt.yolo_txt;geo.boxes` | None |
| Convert colors and prepare model inputs | `img.color;img.prep` | OpenCV core and imgproc |
| Inspect media headers | `media.probe;media.meta` | No codec SDK |
| Run a model | `model.run;model.backend` | [Model SDKs](build.md) |
| Use an application library | e.g. `apps.benchmark` | [Benchmark profiles](../../apps/benchmark/README.md#build) |
| Full CPU library | Omit `DIDPIX_COMPONENTS` in a fresh build tree | [Full dependency table](build.md) |

```sh
cmake -S . -B build/custom -DCMAKE_BUILD_TYPE=Release -DDIDPIX_BUILD_TESTS=OFF "-DDIDPIX_COMPONENTS=fmt.yolo_txt;geo.boxes"
cmake --build build/custom --config Release --parallel 2
cmake --install build/custom --config Release --prefix build/custom-sdk
```

Install compatible third-party development libraries on the consumer
machine for the components that use them. Put the prefixes on
`CMAKE_PREFIX_PATH`. The package also accepts `DIDPIX_MEDIA_ROOT`,
`DIDPIX_FMT_ROOT`, `DIDPIX_MODEL_ROOT` and `DIDPIX_ORT_LIBRARY`.
For a CUDA build, use the matching GPU runtime and toolkit or the same
`DIDPIX_NVIDIA_ROOT` layout described in [build options](build.md).
Make shared libraries available to the OS loader at runtime.

## Install all CPU components

Prepare the dependencies in the [build guide](build.md), including the two
pinned schemas. The example below assumes one SDK prefix with `include`,
`lib` and `share` directories, including `include/nlohmann/json.hpp`.
Set `DEPS` to that absolute prefix in your shell. For split installations,
list the prefixes in `CMAKE_PREFIX_PATH` separated by semicolons and set
each project-specific root to its own prefix.

```sh
cmake -S . -B build/full -DCMAKE_BUILD_TYPE=Release -DDIDPIX_BUILD_TESTS=OFF -DCMAKE_PREFIX_PATH="$DEPS" -DDIDPIX_MEDIA_ROOT="$DEPS" -DDIDPIX_FMT_ROOT="$DEPS" -DDIDPIX_MODEL_ROOT="$DEPS" -DDIDPIX_BENCHMARK_JSON_INCLUDE="$DEPS/include"
cmake --build build/full --config Release --parallel 2
cmake --install build/full --config Release --prefix build/full-sdk
```

To use one workflow, select its library in the consumer project. For
example, save the [offline benchmark example](../../apps/benchmark/README.md)
as `main.cpp` beside this CMakeLists.txt.

```cmake
cmake_minimum_required(VERSION 3.25)
project(measure LANGUAGES CXX)
find_package(DidPix CONFIG REQUIRED COMPONENTS apps.benchmark)
add_executable(measure main.cpp)
target_link_libraries(measure PRIVATE didpix::apps.benchmark)
```

Configure it with the absolute installation and dependency prefixes on the
same search path, for example `"-DCMAKE_PREFIX_PATH=/opt/didpix;/opt/deps"`.
For an offline-only build, see the [Benchmark configuration](../../apps/benchmark/README.md#build).

## Troubleshooting

- **DidPixConfig.cmake missing** — run the install command, then point
  `DidPix_DIR` to the directory containing that file. Use an absolute path
  when consuming from another project.
- **Missing component** — install a new selection in a fresh prefix and
  configure the consumer in a clean build directory.
- **Linker or runtime errors** — match the compiler ABI, architecture,
  build configuration and dependency versions. On Windows, use the same
  runtime configuration for the application and its static libraries.
- **Contributing** — enable `DIDPIX_BUILD_TESTS` and follow the
  [test instructions](build.md). To embed the source directly, see the
  [add_subdirectory example](start.md). Installation rules default to off
  when DidPix is a subproject.
