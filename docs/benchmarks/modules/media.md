# media · modules

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**13 file pairs · 28 kernel cases · 44 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>array.cpp · 2 kernels · 7 scenarios</summary>

[Benchmark](../../../modules/media/benches/array.cpp) · [Tests](../../../modules/media/tests/array.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReadNpyBatch/65536/32` | cpu | 37.774 ms | 2.213 ms | 37.774 ms | 1,776,566,848.1 |
| `ReadNpyBatch/64/1024` | cpu | 6.227 ms | 696.690 µs | 6.226 ms | 10,777,811,754.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Array.ExplicitBigEndianAndFortranOrder` | 61.446 µs | 4.318 µs |
| `Array.LiteralScalarAndForbiddenObjects` | 38.283 µs | 7.184 µs |
| `Array.SelectOneMemberAndCheckBudget` | 611.594 µs | 54.073 µs |
| `Array.MetadataKeepsExactIds` | 272.825 µs | 11.903 µs |
| `Array.OffsetReaderAndIndependentHeaderAndPayloadLimits` | 76.765 µs | 1.613 µs |
| `Array.CompressedPayloadCrossesChunksAndPreservesShapeAndBudget` | 23.441 ms | 1.223 ms |
| `Array.CompressedBooleanValidationAndDeferredChecksum` | 756.017 µs | 79.029 µs |

</details>

<details>
<summary>cloud.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/media/benches/cloud.cpp) · [Tests](../../../modules/media/tests/cloud.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `StreamLidarPly/65536` | cpu | 45.782 ms | 6.932 ms | 45.782 ms | 1,431,488.7 |
| `StreamLidarPly/262144` | cpu | 157.180 ms | 1.831 ms | 157.181 ms | 1,667,796.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Cloud.TypedBatchesAndStableSourceRows` | 177.165 µs | 2.245 µs |
| `Cloud.PointProfilesPreserveMeasuredCoordinates` | 979.068 µs | 50.455 µs |
| `Cloud.UnknownVectorFieldsAndTruncation` | 268.977 µs | 6.311 µs |
| `Cloud.EarlyExitReleasesCompressedStream` | 598.299 µs | 12.955 µs |

</details>

<details>
<summary>depth.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/media/benches/depth.cpp) · [Tests](../../../modules/media/tests/depth.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `LoadDepthPlane/512` | cpu | 33.769 µs | 1.897 µs | 33.765 µs | 7,762,962,209.9 |
| `LoadDepthPlane/2048` | cpu | 1.656 ms | 49.791 µs | 1.657 ms | 2,532,133,243.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Depth.StoredUnitsAndPageSelection` | 192.964 µs | 35.247 µs |
| `Depth.StereoConfidenceAndSeparateColorSensor` | 1.268 ms | 243.530 µs |
| `Depth.NoInventedUnitsOrInvalidMasks` | 627.675 µs | 68.068 µs |

</details>

<details>
<summary>image.cpp · 4 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/media/benches/image.cpp) · [Tests](../../../modules/media/tests/image.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DecodePng/32/0` | cpu | 6.826 µs | 207.044 ns | 6.855 µs | 150,019,738.6 |
| `DecodePng/512/0` | cpu | 1.024 ms | 33.544 µs | 1.024 ms | 256,088,923.7 |
| `DecodePng/32/1` | cpu | 9.376 µs | 354.570 ns | 9.375 µs | 109,218,100.0 |
| `DecodePng/512/1` | cpu | 1.101 ms | 125.414 µs | 1.101 ms | 238,110,702.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Image.KnownPngAndHeader` | 63.821 µs | 3.857 µs |
| `Image.NativeGray16AndLimits` | 156.726 µs | 7.814 µs |
| `Image.ColorProfilesAndPaddedRows` | 336.535 µs | 13.726 µs |
| `Image.LosslessWebpKeepsTransparentEvidence` | 225.766 µs | 9.959 µs |

</details>

<details>
<summary>live.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/media/benches/live.cpp) · [Tests](../../../modules/media/tests/live.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DrainVirtualCameras/8` | cpu | 3.358 ms | 646.211 µs | 6.822 ms | 23,824.0 |
| `DrainVirtualCameras/64` | cpu | 26.904 ms | 2.828 ms | 55.486 ms | 23,788.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Live.BoundedVirtualCameraAndDrain` | 917.141 µs | 52.850 µs |
| `Live.DropAccountingAndCancellation` | 1.860 ms | 108.795 µs |
| `Live.RefuseOtherProtocolsBeforeOpen` | 28.374 µs | 231.000 ns |

</details>

<details>
<summary>mesh.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/media/benches/mesh.cpp) · [Tests](../../../modules/media/tests/mesh.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `LoadObjFaces/4096` | cpu | 2.949 ms | 223.963 µs | 2.949 ms | 1,388,985.1 |
| `LoadObjFaces/65536` | cpu | 35.541 ms | 4.765 ms | 35.573 ms | 1,843,968.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Mesh.ObjIndicesAndShading` | 862.308 µs | 30.407 µs |
| `Mesh.AssetBundles` | 2.625 ms | 97.194 µs |
| `Mesh.RejectPolygonBadIndexAndOversize` | 2.158 ms | 27.381 µs |
| `Mesh.EmbeddedTextureSurvivesGlbWithoutExternalReads` | 1.088 ms | 6.492 µs |

</details>

<details>
<summary>meta.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/media/benches/meta.cpp) · [Tests](../../../modules/media/tests/meta.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ParseExifOrientation/4096` | cpu | 410.853 µs | 56.311 µs | 410.829 µs | 9,969,506.2 |
| `ParseExifOrientation/65536` | cpu | 6.375 ms | 498.701 µs | 6.384 ms | 10,280,337.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Meta.BothByteOrdersAndMalformedOffsets` | 13.766 µs | 601.000 ns |
| `Meta.IndexSkipsPixelsAndRetainsRawColorBytes` | 19.106 µs | 341.000 ns |
| `Meta.SharedImageRetainsOffsetsAndRejectsLateCancellation` | 12.614 µs | 220.000 ns |

</details>

<details>
<summary>probe.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/media/benches/probe.cpp) · [Tests](../../../modules/media/tests/probe.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ProbeOffsetPng/4096` | cpu | 45.915 µs | 8.270 µs | 59.773 µs | 89,207,685.9 |
| `ProbeOffsetPng/65536` | cpu | 704.486 µs | 86.262 µs | 713.269 µs | 93,026,719.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Probe.BoundedSignatureAtCurrentPosition` | 14.377 µs | 110.000 ns |
| `Probe.ContainersAndHintsStayDistinct` | 13.946 µs | 41.000 ns |
| `Probe.OperationsAreProfileSpecific` | 2.735 µs | 300.000 ns |
| `Probe.SharedImageRespectsWindowsBudgetsAndStorageLifetime` | 15.009 µs | 391.000 ns |
| `Probe.FilePrefixAndTailCoverTheExactUnreadWindow` | 251.644 µs | 4.648 µs |

</details>

<details>
<summary>seq.cpp · 2 kernels · 1 scenarios</summary>

[Benchmark](../../../modules/media/benches/seq.cpp) · [Tests](../../../modules/media/tests/seq.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DecodeSparseSequence/256` | cpu | 12.092 ms | 478.580 µs | 12.092 ms | 21,170.3 |
| `DecodeSparseSequence/2048` | cpu | 84.846 ms | 3.887 ms | 84.847 ms | 24,137.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Sequence.LazyReverseRequestsPreserveGapsAndRepeats` | 60.865 µs | 1.213 µs |

</details>

<details>
<summary>tiff.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/media/benches/tiff.cpp) · [Tests](../../../modules/media/tests/tiff.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReadTiledPage/512` | cpu | 65.976 µs | 2.798 µs | 65.974 µs | 3,973,327,967.1 |
| `ReadTiledPage/2048` | cpu | 3.238 ms | 59.502 µs | 3.238 ms | 1,295,332,422.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Tiff.WindowAcrossFourTilesAndTwoPages` | 208.053 µs | 6.273 µs |
| `Tiff.StripAndWriteCeiling` | 261.353 µs | 10.169 µs |

</details>

<details>
<summary>time.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/media/benches/time.cpp) · [Tests](../../../modules/media/tests/time.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SeekFrameTimestamps/4096` | cpu | 174.408 µs | 14.364 µs | 174.393 µs | 23,485,204.7 |
| `SeekFrameTimestamps/65536` | cpu | 3.624 ms | 273.061 µs | 3.624 ms | 18,082,389.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Time.VariableRateGapAndDuplicateTimestamps` | 7.173 µs | 129.000 ns |
| `Time.RejectUnmarkedDiscontinuity` | 13.436 µs | 141.000 ns |

</details>

<details>
<summary>video.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/media/benches/video.cpp) · [Tests](../../../modules/media/tests/video.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DecodeVideoStream/64` | cpu | 12.054 ms | 1.005 ms | 12.054 ms | 5,309.3 |
| `DecodeVideoStream/512` | cpu | 83.455 ms | 4.331 ms | 83.456 ms | 6,135.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Video.VariableRateFramesDrainAndSeek` | 538.496 µs | 12.914 µs |
| `Video.RejectDuplicatePtsAndShortOutput` | 226.157 µs | 1.723 µs |
| `Video.LimitedRangeLumaUsesVideoBlackAndWhite` | 216.920 µs | 5.450 µs |

</details>

<details>
<summary>volume.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/media/benches/volume.cpp) · [Tests](../../../modules/media/tests/volume.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `InflateVoxelGrid/64` | cpu | 793.472 µs | 11.473 µs | 793.496 µs | 330,375,992.0 |
| `InflateVoxelGrid/256` | cpu | 46.302 ms | 1.882 ms | 46.323 ms | 362,340,337.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Volume.PhysicalGridChannelsAndOwnership` | 938.371 µs | 8.396 µs |
| `Volume.UnknownIsNotFree` | 1.845 ms | 14.227 µs |
| `Volume.RejectMismatchedShapeAndContradictoryEvidence` | 42.690 µs | 101.000 ns |

</details>

## Earlier measurements
<!-- current:end -->

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/media.md) · [Component](../../../modules/media)

**13 file pairs · 28 Release cases · 44 Debug scenarios**

Encoded images, arrays, video and spatial formats. Codec and stream setup vary by workload. Live fixtures do not measure a remote camera network.

## Measurements

[array](#array) · [cloud](#cloud) · [depth](#depth) · [image](#image) · [live](#live) · [mesh](#mesh) · [meta](#meta) · [probe](#probe) · [seq](#seq) · [tiff](#tiff) · [time](#time) · [video](#video) · [volume](#volume)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### array

[Benchmark](../../../modules/media/benches/array.cpp) · [Correctness tests](../../../modules/media/tests/array.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadNpyBatch/65536/32` | CPU | 31.508 ms | 987.33 µs | 31.508 ms | 2,129,916,438 |
| `ReadNpyBatch/64/1024` | CPU | 4.194 ms | 628.17 µs | 4.194 ms | 16,002,489,477 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Array.ExplicitBigEndianAndFortranOrder` | 64.30 µs | 2.79 µs |
| `Array.LiteralScalarAndForbiddenObjects` | 21.84 µs | 852.0 ns |
| `Array.SelectOneMemberAndCheckBudget` | 407.37 µs | 34.96 µs |
| `Array.MetadataKeepsExactIds` | 260.51 µs | 72.26 µs |
| `Array.OffsetReaderAndIndependentHeaderAndPayloadLimits` | 75.54 µs | 5.45 µs |
| `Array.CompressedPayloadCrossesChunksAndPreservesShapeAndBudget` | 19.835 ms | 472.47 µs |
| `Array.CompressedBooleanValidationAndDeferredChecksum` | 457.03 µs | 95.25 µs |

</details>

### cloud

[Benchmark](../../../modules/media/benches/cloud.cpp) · [Correctness tests](../../../modules/media/tests/cloud.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `StreamLidarPly/65536` | CPU | 32.154 ms | 1.550 ms | 32.154 ms | 2,038,193 |
| `StreamLidarPly/262144` | CPU | 140.855 ms | 17.505 ms | 140.948 ms | 1,861,094 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Cloud.TypedBatchesAndStableSourceRows` | 167.87 µs | 24.11 µs |
| `Cloud.PointProfilesPreserveMeasuredCoordinates` | 736.32 µs | 19.97 µs |
| `Cloud.UnknownVectorFieldsAndTruncation` | 239.04 µs | 37.66 µs |
| `Cloud.EarlyExitReleasesCompressedStream` | 477.05 µs | 18.73 µs |

</details>

### depth

[Benchmark](../../../modules/media/benches/depth.cpp) · [Correctness tests](../../../modules/media/tests/depth.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `LoadDepthPlane/512` | CPU | 29.31 µs | 3.02 µs | 29.31 µs | 8,943,233,462 |
| `LoadDepthPlane/2048` | CPU | 1.577 ms | 62.40 µs | 1.577 ms | 2,659,010,994 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Depth.StoredUnitsAndPageSelection` | 130.52 µs | 11.16 µs |
| `Depth.StereoConfidenceAndSeparateColorSensor` | 898.54 µs | 162.01 µs |
| `Depth.NoInventedUnitsOrInvalidMasks` | 477.60 µs | 55.08 µs |

</details>

### image

[Benchmark](../../../modules/media/benches/image.cpp) · [Correctness tests](../../../modules/media/tests/image.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DecodePng/32/0` | CPU | 6.12 µs | 216.3 ns | 6.12 µs | 167,234,383 |
| `DecodePng/512/0` | CPU | 811.24 µs | 39.78 µs | 811.25 µs | 323,138,431 |
| `DecodePng/32/1` | CPU | 7.32 µs | 563.7 ns | 7.32 µs | 139,822,085 |
| `DecodePng/512/1` | CPU | 852.14 µs | 48.49 µs | 852.15 µs | 307,631,628 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Image.KnownPngAndHeader` | 59.59 µs | 11.21 µs |
| `Image.NativeGray16AndLimits` | 189.25 µs | 3.13 µs |
| `Image.ColorProfilesAndPaddedRows` | 337.60 µs | 26.26 µs |
| `Image.LosslessWebpKeepsTransparentEvidence` | 195.56 µs | 5.34 µs |

</details>

### live

[Benchmark](../../../modules/media/benches/live.cpp) · [Correctness tests](../../../modules/media/tests/live.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DrainVirtualCameras/8` | CPU | 2.381 ms | 749.17 µs | 5.034 ms | 33,603 |
| `DrainVirtualCameras/64` | CPU | 18.811 ms | 4.305 ms | 40.638 ms | 34,023 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Live.BoundedVirtualCameraAndDrain` | 795.17 µs | 7.87 µs |
| `Live.DropAccountingAndCancellation` | 1.582 ms | 344.16 µs |
| `Live.RefuseOtherProtocolsBeforeOpen` | 23.01 µs | 542.0 ns |

</details>

### mesh

[Benchmark](../../../modules/media/benches/mesh.cpp) · [Correctness tests](../../../modules/media/tests/mesh.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `LoadObjFaces/4096` | CPU | 2.350 ms | 243.63 µs | 2.350 ms | 1,742,993 |
| `LoadObjFaces/65536` | CPU | 28.554 ms | 1.523 ms | 28.554 ms | 2,295,157 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Mesh.ObjIndicesAndShading` | 1.100 ms | 180.65 µs |
| `Mesh.AssetBundles` | 4.055 ms | 145.92 µs |
| `Mesh.RejectPolygonBadIndexAndOversize` | 3.417 ms | 227.01 µs |
| `Mesh.EmbeddedTextureSurvivesGlbWithoutExternalReads` | 1.399 ms | 71.92 µs |

</details>

### meta

[Benchmark](../../../modules/media/benches/meta.cpp) · [Correctness tests](../../../modules/media/tests/meta.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ParseExifOrientation/4096` | CPU | 289.70 µs | 16.98 µs | 289.67 µs | 14,138,832 |
| `ParseExifOrientation/65536` | CPU | 4.902 ms | 474.18 µs | 4.905 ms | 13,368,463 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Meta.BothByteOrdersAndMalformedOffsets` | 11.28 µs | 120.0 ns |
| `Meta.IndexSkipsPixelsAndRetainsRawColorBytes` | 16.94 µs | 211.0 ns |
| `Meta.SharedImageRetainsOffsetsAndRejectsLateCancellation` | 10.80 µs | 151.0 ns |

</details>

### probe

[Benchmark](../../../modules/media/benches/probe.cpp) · [Correctness tests](../../../modules/media/tests/probe.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ProbeOffsetPng/4096` | CPU | 32.81 µs | 912.0 ns | 32.81 µs | 124,840,227 |
| `ProbeOffsetPng/65536` | CPU | 529.65 µs | 36.40 µs | 529.60 µs | 123,735,664 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Probe.BoundedSignatureAtCurrentPosition` | 15.28 µs | 411.0 ns |
| `Probe.ContainersAndHintsStayDistinct` | 13.36 µs | 661.0 ns |
| `Probe.OperationsAreProfileSpecific` | 2.75 µs | 20.0 ns |
| `Probe.SharedImageRespectsWindowsBudgetsAndStorageLifetime` | 15.11 µs | 201.0 ns |
| `Probe.FilePrefixAndTailCoverTheExactUnreadWindow` | 234.13 µs | 2.48 µs |

</details>

### seq

[Benchmark](../../../modules/media/benches/seq.cpp) · [Correctness tests](../../../modules/media/tests/seq.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DecodeSparseSequence/256` | CPU | 9.473 ms | 511.06 µs | 9.473 ms | 27,024 |
| `DecodeSparseSequence/2048` | CPU | 73.469 ms | 1.567 ms | 73.481 ms | 27,876 |

<details>
<summary>Debug scenarios (1)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Sequence.LazyReverseRequestsPreserveGapsAndRepeats` | 83.96 µs | 9.18 µs |

</details>

### tiff

[Benchmark](../../../modules/media/benches/tiff.cpp) · [Correctness tests](../../../modules/media/tests/tiff.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadTiledPage/512` | CPU | 55.46 µs | 10.24 µs | 55.46 µs | 4,726,565,810 |
| `ReadTiledPage/2048` | CPU | 2.734 ms | 164.87 µs | 2.734 ms | 1,533,928,765 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Tiff.WindowAcrossFourTilesAndTwoPages` | 237.44 µs | 38.30 µs |
| `Tiff.StripAndWriteCeiling` | 374.51 µs | 8.44 µs |

</details>

### time

[Benchmark](../../../modules/media/benches/time.cpp) · [Correctness tests](../../../modules/media/tests/time.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SeekFrameTimestamps/4096` | CPU | 152.32 µs | 9.00 µs | 152.28 µs | 26,890,248 |
| `SeekFrameTimestamps/65536` | CPU | 3.179 ms | 249.18 µs | 3.179 ms | 20,618,494 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Time.VariableRateGapAndDuplicateTimestamps` | 4.81 µs | 20.0 ns |
| `Time.RejectUnmarkedDiscontinuity` | 9.92 µs | 410.0 ns |

</details>

### video

[Benchmark](../../../modules/media/benches/video.cpp) · [Correctness tests](../../../modules/media/tests/video.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DecodeVideoStream/64` | CPU | 8.908 ms | 311.24 µs | 8.916 ms | 7,185 |
| `DecodeVideoStream/512` | CPU | 69.580 ms | 1.160 ms | 69.581 ms | 7,358 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Video.VariableRateFramesDrainAndSeek` | 418.54 µs | 12.10 µs |
| `Video.RejectDuplicatePtsAndShortOutput` | 158.29 µs | 2.81 µs |
| `Video.LimitedRangeLumaUsesVideoBlackAndWhite` | 165.54 µs | 18.85 µs |

</details>

### volume

[Benchmark](../../../modules/media/benches/volume.cpp) · [Correctness tests](../../../modules/media/tests/volume.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `InflateVoxelGrid/64` | CPU | 664.10 µs | 9.18 µs | 664.14 µs | 394,738,453 |
| `InflateVoxelGrid/256` | CPU | 39.269 ms | 573.16 µs | 39.269 ms | 427,243,357 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Volume.PhysicalGridChannelsAndOwnership` | 667.16 µs | 11.96 µs |
| `Volume.UnknownIsNotFree` | 1.593 ms | 206.80 µs |
| `Volume.RejectMismatchedShapeAndContradictoryEvidence` | 44.14 µs | 10.92 µs |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)
