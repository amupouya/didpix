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
| `ReadNpyBatch/65536/32` | cpu | 35.710 ms | 1.481 ms | 35.711 ms | 1,879,258,653.9 |
| `ReadNpyBatch/64/1024` | cpu | 4.249 ms | 152.929 µs | 4.249 ms | 15,795,078,047.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Array.ExplicitBigEndianAndFortranOrder` | 34.385 µs | 90.000 ns |
| `Array.LiteralScalarAndForbiddenObjects` | 19.637 µs | 50.000 ns |
| `Array.SelectOneMemberAndCheckBudget` | 340.783 µs | 5.560 µs |
| `Array.MetadataKeepsExactIds` | 166.555 µs | 14.026 µs |
| `Array.OffsetReaderAndIndependentHeaderAndPayloadLimits` | 48.843 µs | 200.000 ns |
| `Array.CompressedPayloadCrossesChunksAndPreservesShapeAndBudget` | 14.269 ms | 144.092 µs |
| `Array.CompressedBooleanValidationAndDeferredChecksum` | 378.214 µs | 5.350 µs |

</details>

<details>
<summary>cloud.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/media/benches/cloud.cpp) · [Tests](../../../modules/media/tests/cloud.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `StreamLidarPly/65536` | cpu | 37.193 ms | 1.306 ms | 37.194 ms | 1,762,060.9 |
| `StreamLidarPly/262144` | cpu | 134.943 ms | 6.196 ms | 134.956 ms | 1,942,626.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Cloud.TypedBatchesAndStableSourceRows` | 129.134 µs | 2.315 µs |
| `Cloud.PointProfilesPreserveMeasuredCoordinates` | 688.179 µs | 26.210 µs |
| `Cloud.UnknownVectorFieldsAndTruncation` | 209.575 µs | 17.644 µs |
| `Cloud.EarlyExitReleasesCompressedStream` | 454.367 µs | 9.338 µs |

</details>

<details>
<summary>depth.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/media/benches/depth.cpp) · [Tests](../../../modules/media/tests/depth.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `LoadDepthPlane/512` | cpu | 31.150 µs | 245.295 ns | 31.149 µs | 8,415,556,474.9 |
| `LoadDepthPlane/2048` | cpu | 1.491 ms | 51.825 µs | 1.491 ms | 2,812,304,044.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Depth.StoredUnitsAndPageSelection` | 100.761 µs | 2.545 µs |
| `Depth.StereoConfidenceAndSeparateColorSensor` | 836.279 µs | 47.219 µs |
| `Depth.NoInventedUnitsOrInvalidMasks` | 406.448 µs | 15.891 µs |

</details>

<details>
<summary>image.cpp · 4 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/media/benches/image.cpp) · [Tests](../../../modules/media/tests/image.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DecodePng/32/0` | cpu | 5.623 µs | 90.270 ns | 5.631 µs | 182,095,539.2 |
| `DecodePng/512/0` | cpu | 783.668 µs | 12.448 µs | 784.539 µs | 334,508,980.9 |
| `DecodePng/32/1` | cpu | 7.174 µs | 120.986 ns | 7.173 µs | 142,730,806.9 |
| `DecodePng/512/1` | cpu | 884.820 µs | 38.575 µs | 884.851 µs | 296,268,255.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Image.KnownPngAndHeader` | 39.876 µs | 342.000 ns |
| `Image.NativeGray16AndLimits` | 102.433 µs | 1.232 µs |
| `Image.ColorProfilesAndPaddedRows` | 217.200 µs | 9.427 µs |
| `Image.LosslessWebpKeepsTransparentEvidence` | 140.265 µs | 1.082 µs |

</details>

<details>
<summary>live.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/media/benches/live.cpp) · [Tests](../../../modules/media/tests/live.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DrainVirtualCameras/8` | cpu | 2.112 ms | 150.272 µs | 4.604 ms | 37,876.1 |
| `DrainVirtualCameras/64` | cpu | 15.765 ms | 1.163 ms | 36.377 ms | 40,596.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Live.BoundedVirtualCameraAndDrain` | 562.913 µs | 1.082 µs |
| `Live.DropAccountingAndCancellation` | 1.220 ms | 79.810 µs |
| `Live.RefuseOtherProtocolsBeforeOpen` | 21.351 µs | 1.502 µs |

</details>

<details>
<summary>mesh.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/media/benches/mesh.cpp) · [Tests](../../../modules/media/tests/mesh.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `LoadObjFaces/4096` | cpu | 1.962 ms | 60.887 µs | 1.962 ms | 2,087,656.5 |
| `LoadObjFaces/65536` | cpu | 26.930 ms | 818.288 µs | 26.930 ms | 2,433,582.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Mesh.ObjIndicesAndShading` | 718.817 µs | 18.675 µs |
| `Mesh.AssetBundles` | 2.157 ms | 26.189 µs |
| `Mesh.RejectPolygonBadIndexAndOversize` | 2.330 ms | 157.166 µs |
| `Mesh.EmbeddedTextureSurvivesGlbWithoutExternalReads` | 993.375 µs | 7.364 µs |

</details>

<details>
<summary>meta.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/media/benches/meta.cpp) · [Tests](../../../modules/media/tests/meta.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ParseExifOrientation/4096` | cpu | 278.430 µs | 12.138 µs | 278.402 µs | 14,711,047.4 |
| `ParseExifOrientation/65536` | cpu | 4.370 ms | 148.935 µs | 4.370 ms | 14,997,077.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Meta.BothByteOrdersAndMalformedOffsets` | 10.490 µs | 181.000 ns |
| `Meta.IndexSkipsPixelsAndRetainsRawColorBytes` | 14.698 µs | 271.000 ns |
| `Meta.SharedImageRetainsOffsetsAndRejectsLateCancellation` | 9.728 µs | 140.000 ns |

</details>

<details>
<summary>probe.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/media/benches/probe.cpp) · [Tests](../../../modules/media/tests/probe.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ProbeOffsetPng/4096` | cpu | 30.585 µs | 1.446 µs | 30.583 µs | 133,920,835.4 |
| `ProbeOffsetPng/65536` | cpu | 469.288 µs | 24.096 µs | 469.253 µs | 139,649,827.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Probe.BoundedSignatureAtCurrentPosition` | 11.963 µs | 170.000 ns |
| `Probe.ContainersAndHintsStayDistinct` | 11.722 µs | 80.000 ns |
| `Probe.OperationsAreProfileSpecific` | 2.355 µs | 0.000 ns |
| `Probe.SharedImageRespectsWindowsBudgetsAndStorageLifetime` | 13.725 µs | 151.000 ns |
| `Probe.FilePrefixAndTailCoverTheExactUnreadWindow` | 202.492 µs | 3.728 µs |

</details>

<details>
<summary>seq.cpp · 2 kernels · 1 scenarios</summary>

[Benchmark](../../../modules/media/benches/seq.cpp) · [Tests](../../../modules/media/tests/seq.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DecodeSparseSequence/256` | cpu | 9.477 ms | 481.300 µs | 9.478 ms | 27,011.5 |
| `DecodeSparseSequence/2048` | cpu | 73.780 ms | 1.212 ms | 73.791 ms | 27,758.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Sequence.LazyReverseRequestsPreserveGapsAndRepeats` | 58.340 µs | 7.655 µs |

</details>

<details>
<summary>tiff.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/media/benches/tiff.cpp) · [Tests](../../../modules/media/tests/tiff.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReadTiledPage/512` | cpu | 54.208 µs | 2.843 µs | 54.210 µs | 4,835,851,782.3 |
| `ReadTiledPage/2048` | cpu | 2.608 ms | 82.138 µs | 2.608 ms | 1,608,038,756.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Tiff.WindowAcrossFourTilesAndTwoPages` | 167.636 µs | 2.615 µs |
| `Tiff.StripAndWriteCeiling` | 184.749 µs | 18.695 µs |

</details>

<details>
<summary>time.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/media/benches/time.cpp) · [Tests](../../../modules/media/tests/time.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SeekFrameTimestamps/4096` | cpu | 149.354 µs | 5.048 µs | 149.341 µs | 27,424,797.4 |
| `SeekFrameTimestamps/65536` | cpu | 2.907 ms | 28.766 µs | 2.907 ms | 22,543,606.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Time.VariableRateGapAndDuplicateTimestamps` | 4.599 µs | 211.000 ns |
| `Time.RejectUnmarkedDiscontinuity` | 9.217 µs | 230.000 ns |

</details>

<details>
<summary>video.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/media/benches/video.cpp) · [Tests](../../../modules/media/tests/video.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DecodeVideoStream/64` | cpu | 9.653 ms | 575.842 µs | 9.653 ms | 6,630.0 |
| `DecodeVideoStream/512` | cpu | 71.031 ms | 523.704 µs | 71.043 ms | 7,208.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Video.VariableRateFramesDrainAndSeek` | 429.751 µs | 29.285 µs |
| `Video.RejectDuplicatePtsAndShortOutput` | 174.229 µs | 29.675 µs |
| `Video.LimitedRangeLumaUsesVideoBlackAndWhite` | 136.427 µs | 932.000 ns |

</details>

<details>
<summary>volume.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/media/benches/volume.cpp) · [Tests](../../../modules/media/tests/volume.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `InflateVoxelGrid/64` | cpu | 672.727 µs | 19.349 µs | 672.730 µs | 389,673,649.2 |
| `InflateVoxelGrid/256` | cpu | 40.314 ms | 1.219 ms | 40.314 ms | 416,165,993.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Volume.PhysicalGridChannelsAndOwnership` | 632.383 µs | 862.000 ns |
| `Volume.UnknownIsNotFree` | 1.344 ms | 33.694 µs |
| `Volume.RejectMismatchedShapeAndContradictoryEvidence` | 24.746 µs | 2.854 µs |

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
