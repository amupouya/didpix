# Third-party software and data

[DidPix](README.md) is distributed as C++ source under the [MIT license](LICENSE).
That license covers DidPix's own code. The source checkout does not contain
a prebuilt SDK, downloaded training data or pretrained network weights.

## Build inputs

The [build guide](docs/tutor/build.md) lists the versions and development
files used by each component. The portable preset has no third-party SDK
requirement. Enabling tests can fetch GoogleTest. A custom build may use
the following projects.

| Area | Projects and upstream terms |
| --- | --- |
| Geometry | [GEOS](https://libgeos.org/) and [wide-integer](https://github.com/ckormanyos/wide-integer/tree/5d918dd00a0b454dd9446779c0beaaef267b3740) |
| Images and arrays | [OpenCV](https://opencv.org/license/), [libspng](https://github.com/randy408/libspng), [libjpeg-turbo](https://github.com/libjpeg-turbo/libjpeg-turbo), [libwebp](https://chromium.googlesource.com/webm/libwebp/), [libtiff](https://libtiff.gitlab.io/libtiff/), [libzip](https://libzip.org/) |
| Video and spatial media | [FFmpeg](https://ffmpeg.org/legal.html), [LASzip](https://github.com/LASzip/LASzip), [Assimp](https://github.com/assimp/assimp) |
| Records and formats | [CRC32C](https://github.com/google/crc32c), [zlib](https://zlib.net/), [LibYAML](https://github.com/yaml/libyaml), [libxml2](https://gitlab.gnome.org/GNOME/libxml2), [RapidJSON](https://github.com/Tencent/rapidjson), [simdutf](https://github.com/simdutf/simdutf), [libcsv](https://github.com/rgamble/libcsv), [Valijson](https://github.com/tristanpenman/valijson) |
| Models | [OpenSSL](https://github.com/openssl/openssl), [Protobuf](https://github.com/protocolbuffers/protobuf), [ONNX](https://github.com/onnx/onnx/tree/v1.19.1), [ONNX Runtime](https://github.com/microsoft/onnxruntime), [NVIDIA CUDA](https://docs.nvidia.com/cuda/eula/index.html) and [cuDNN](https://developer.nvidia.com/cudnn) |
| Reports and tests | [JSON for Modern C++](https://github.com/nlohmann/json), [GoogleTest](https://github.com/google/googletest), [Google Benchmark](https://github.com/google/benchmark) |

## Schemas and redistribution

The OpenLABEL adapter embeds the supplied [OpenLABEL 1.0 schema](https://github.com/Vicomtech/video-content-description-VCD/blob/b5111f580cdcc069019ffcb2b6c7d5c870034de2/schema/openlabel_json_schema-v1.0.0.json)
at build time. Copyright (c) 2021 Vicomtech. Include its [MIT notice](https://github.com/Vicomtech/video-content-description-VCD/blob/b5111f580cdcc069019ffcb2b6c7d5c870034de2/LICENSE)
when redistributing that build. Model inspection generates code from
[onnx.proto](https://github.com/onnx/onnx/blob/v1.19.1/onnx/onnx.proto).
See the [ONNX license](https://github.com/onnx/onnx/blob/v1.19.1/LICENSE).

When shipping binaries, review the notices and redistribution terms for
the exact components linked or embedded, including header-only code and
transitive SDK dependencies. The FFmpeg configuration and choice of codecs
matter. The install command does not bundle all external runtimes or their
license files.

## Validation assets

The small ONNX test fixtures exercise known inputs, shapes and outputs.
Downloaded validation datasets and model files remain separate. See the
[validation guide](val/README.md) and [benchmark experiments](apps/benchmark/val/README.md)
for workload provenance and setup. Check upstream dataset and model terms
before downloading or sharing those inputs.
