# Read media and labels

[Tutorial](README.md) · [Benchmark reports](../benchmarks/README.md)

Select a family with `DIDPIX_COMPONENTS` and link its target, such as
`didpix::media.tiff`. Each family has a [public header](../../modules/media/include/didpix/media)
and [standalone C++ tests](../../modules/media/tests). Codec types stay private.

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
has a [public header](../../modules/fmt/include/didpix/fmt) and
[independent C++ tests](../../modules/fmt/tests).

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
The [COCO to YOLO example](../../tests/fmt/coco_yolo.cpp) shows how to preserve a
sparse class ID, check the export and compare the result in pixels.
