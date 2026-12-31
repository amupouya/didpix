# Build and test the library

[Install](install.md) · [CMake targets](components.md) · [Tutorial](README.md) · [Benchmark reports](../benchmarks/README.md)

For the full build, install the OpenCV 4 C++ development files for `core` and
`imgproc`. If CMake cannot find them, pass `-DOpenCV_DIR=/path/to/opencv4`
to the configure command, pointing to the directory containing `OpenCVConfig.cmake`.

Benchmark uses nlohmann JSON headers privately. Follow the
[offline or live setup](../../apps/benchmark/README.md#build) to configure
the include directory. Other selective builds omit this dependency.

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

See [Native benchmarks](../../benches/README.md) for per-file scenario timings,
isolated workloads and paired comparisons. The [report index](../benchmarks/README.md)
links to measurements, input sizes and limitations for each component.

## Run sanitizers on Linux

For a full dependency build with GCC, use a fresh directory. Set up the SDKs
above and use the same test data as your regular build. This configuration
also exercises a non-PIE consumer loading Assimp and libzip together.

```sh
cmake -S . -B build/sanitize -DCMAKE_BUILD_TYPE=Debug -DDIDPIX_BUILD_TESTS=ON \
  "-DCMAKE_CXX_FLAGS_DEBUG=-g0 -O0 -fno-omit-frame-pointer -fno-pie -fsanitize=address,undefined -fno-sanitize-recover=all" \
  -DCMAKE_EXE_LINKER_FLAGS=-no-pie
cmake --build build/sanitize --parallel 2
ctest --test-dir build/sanitize -j1 --timeout 150 --output-on-failure --no-tests=error
```

- Use an ASan-instrumented Protobuf Lite runtime matching the headers and
  generated sources. Mixed builds can disagree about which elements of a
  repeated field are accessible. Keep container checks enabled. Match the
  Abseil build configuration when compiling the runtime.
- Make the shared libraries visible to the loader **before building**.
  GoogleTest discovery runs the test executables during the build. Some
  FFmpeg packages load SDL3 dynamically through an SDL2 compatibility library.
- Set `DIDPIX_TEST_SAM` to the [SlimSAM input directory](../../apps/autolabel/val/extended/README.md)
  containing `vision_encoder.onnx` and `prompt_encoder_mask_decoder.onnx` to
  include the real-session test. Without these files it reports a skip.
- If model or archive checks fail, isolate the relevant cases with
  `ctest --test-dir build/sanitize -R '^(model[.]graph|fmt[.]tf|media[.]Codecs)[.]' --output-on-failure`.

## Contributing

See the [contribution guide](../../CONTRIBUTING.md) for issue forms, pull requests and verification steps.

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

DidPix is distributed under the [MIT License](../../LICENSE).
Third-party dependencies retain their respective licenses.
