# scene · modules

## Fixed-camera depth

The [depth benchmark](../../../modules/scene/benches/depth.cpp) compares two
ways to produce the same interleaved XYZ and validity arrays. The one-shot
route computes calibrated rays on demand. The prepared route keeps two
doubles per pixel and reuses them across frames. Both use preallocated
outputs and a synthetic uint16 plane at 2 m. The final parameter of
`BackProjectDepth` selects one-shot (0) or prepared (1).

| Frame | One-shot | Prepared | Ray storage |
| --- | ---: | ---: | ---: |
| 640 × 480 | 8.29 ms | 1.73 ms | 4.69 MiB |
| 1280 × 960 | 26.20 ms | 6.32 ms | 18.75 MiB |

Median wall times over three repetitions on one logical CPU in a Linux
x86-64 Release build with GCC 15.2. CPU frequency scaling was enabled.
Preparation and frame decoding are excluded. The [camera example](../../tutor/images.md#reuse-a-calibrated-depth-camera)
shows when a table must be rebuilt. The full suite below retains its
original revision and timings.

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**9 file pairs · 23 kernel cases · 27 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>attr.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/scene/benches/attr.cpp) · [Tests](../../../modules/scene/tests/attr.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ResolveStablePointIds/4096` | cpu | 8.530 µs | 379.815 ns | 8.529 µs | 480,199,203.0 |
| `ResolveStablePointIds/65536` | cpu | 131.599 µs | 6.379 µs | 131.598 µs | 497,998,864.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Attr.UnknownStridedFieldsAndStableIDs` | 49.293 µs | 5.511 µs |
| `Attr.ExactLargeClassAndIntensity` | 24.156 µs | 2.265 µs |
| `Attr.RejectMalformedColumnsAndAliasing` | 60.003 µs | 6.382 µs |

</details>

<details>
<summary>calib.cpp · 7 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/scene/benches/calib.cpp) · [Tests](../../../modules/scene/tests/calib.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `FindCalibrationIntervals/4096` | cpu | 23.019 µs | 1.891 µs | 23.017 µs | 177,938,237.6 |
| `FindCalibrationIntervals/65536` | cpu | 365.715 µs | 32.458 µs | 365.682 µs | 179,199,824.2 |
| `ProjectBatch/65536` | cpu | 3.463 ms | 227.304 µs | 3.463 ms | 18,924,640.6 |
| `ProjectBatch/262144` | cpu | 14.760 ms | 948.042 µs | 14.760 ms | 17,760,543.1 |
| `ProjectRotated/262144` | cpu | 14.296 ms | 930.819 µs | 14.295 ms | 18,337,230.2 |
| `ProjectWithDepth/65536` | cpu | 4.059 ms | 368.192 µs | 4.059 ms | 16,145,177.5 |
| `ProjectWithDepth/262144` | cpu | 16.344 ms | 1.528 ms | 16.343 ms | 16,039,180.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Calib.VersionsGapsAndMetricChain` | 21.270 µs | 80.000 ns |
| `Calib.MovingRigAtLargeEpoch` | 14.528 µs | 41.000 ns |
| `Calib.PixelTransformAndVisibility` | 16.080 µs | 150.000 ns |
| `Calib.SignedCameraDepthAndInvalidEvidence` | 9.347 µs | 20.000 ns |

</details>

<details>
<summary>clock.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/scene/benches/clock.cpp) · [Tests](../../../modules/scene/tests/clock.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `StampVideoTicks/4096` | cpu | 95.900 µs | 3.133 µs | 96.011 µs | 42,711,183.3 |
| `StampVideoTicks/65536` | cpu | 1.545 ms | 6.056 µs | 1.545 ms | 42,425,599.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Clock.RationalTimeWithoutFrameDrift` | 6.041 µs | 19.000 ns |
| `Clock.ExtremesBeforeAndAfterOffset` | 11.512 µs | 240.000 ns |

</details>

<details>
<summary>cloud.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/scene/benches/cloud.cpp) · [Tests](../../../modules/scene/tests/cloud.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ScanPoints/64` | cpu | 1.893 µs | 323.265 ns | 1.893 µs | 33,811,038.9 |
| `ScanPoints/4096` | cpu | 118.926 µs | 15.883 µs | 119.011 µs | 34,441,677.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Cloud.OverlappingSweepsPreserveEverySource` | 56.707 µs | 2.745 µs |
| `Cloud.SeparateMissingNonfiniteFilteredAndOutside` | 6.592 µs | 320.000 ns |
| `Cloud.BoundedBlocksAndCancellation` | 15.823 ms | 651.489 µs |

</details>

<details>
<summary>depth.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/scene/benches/depth.cpp) · [Tests](../../../modules/scene/tests/depth.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DecodeDepthMeters/256` | cpu | 1.348 ms | 19.873 µs | 1.348 ms | 48,628,707.4 |
| `DecodeDepthMeters/1024` | cpu | 21.522 ms | 189.957 µs | 21.523 ms | 48,720,484.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Depth.UnitsValidityAndAbsolutePixelCoordinates` | 19.627 µs | 992.000 ns |
| `Depth.RelativeAndStereo` | 17.273 µs | 121.000 ns |
| `Depth.ZBufferOcclusionAndMissingTarget` | 21.831 µs | 371.000 ns |

</details>

<details>
<summary>mesh.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/scene/benches/mesh.cpp) · [Tests](../../../modules/scene/tests/mesh.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SampleTriangle/4096` | cpu | 337.237 µs | 49.884 µs | 337.207 µs | 12,145,768.2 |
| `SampleTriangle/65536` | cpu | 5.267 ms | 674.949 µs | 5.267 ms | 12,442,010.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Mesh.OriginalFacesAndPerCornerUV` | 22.984 µs | 1.894 µs |
| `Mesh.LossAndSharedTargets` | 38.242 µs | 311.000 ns |
| `Mesh.InvalidAttachments` | 17.994 µs | 1.833 µs |

</details>

<details>
<summary>sensor.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/scene/benches/sensor.cpp) · [Tests](../../../modules/scene/tests/sensor.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `OrderSensorRecords/4096` | cpu | 220.393 µs | 8.811 µs | 220.382 µs | 18,585,013.3 |
| `OrderSensorRecords/65536` | cpu | 6.555 ms | 540.948 µs | 6.555 ms | 9,997,685.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Sensor.PreserveSourceAndResolveDuplicates` | 11.552 µs | 1.954 µs |
| `Sensor.EmptyAndMalformedStreams` | 14.808 µs | 992.000 ns |

</details>

<details>
<summary>sync.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/scene/benches/sync.cpp) · [Tests](../../../modules/scene/tests/sync.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MatchCameraTicks/4096` | cpu | 370.920 µs | 56.118 µs | 370.881 µs | 11,042,799.2 |
| `MatchCameraTicks/65536` | cpu | 10.219 ms | 603.695 µs | 10.227 ms | 6,413,053.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Sync.OffsetToleranceCutsAndMissingViews` | 34.806 µs | 2.665 µs |
| `Sync.IrregularStreamAgainstEnumeration` | 9.697 ms | 404.694 µs |
| `Sync.RigIdentity` | 51.247 µs | 60.000 ns |

</details>

<details>
<summary>volume.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/scene/benches/volume.cpp) · [Tests](../../../modules/scene/tests/volume.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `BorrowVolumeSections/4096` | cpu | 931.568 µs | 103.671 µs | 931.505 µs | 4,396,887.1 |
| `BorrowVolumeSections/65536` | cpu | 12.963 ms | 802.890 µs | 12.977 ms | 5,055,631.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Volume.PhysicalSectionsPreserveStridesAndChannels` | 18.956 µs | 140.000 ns |
| `Volume.SparseThreeStateSectionsAcrossAllAxes` | 21.931 µs | 60.000 ns |
| `Volume.LinearFieldAndUnknownSupport` | 19.797 µs | 50.000 ns |
| `Volume.SparseHugeGridDoesNotRequireDenseStorage` | 5.771 µs | 30.000 ns |

</details>

## Earlier measurements
<!-- current:end -->

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/images.md) · [Component](../../../modules/scene)

**9 file pairs · 23 Release cases · 27 Debug scenarios**

Sensor synchronization, calibration, point sets and depth maps. The inputs are already decoded.

## Measurements

[attr](#attr) · [calib](#calib) · [clock](#clock) · [cloud](#cloud) · [depth](#depth) · [mesh](#mesh) · [sensor](#sensor) · [sync](#sync) · [volume](#volume)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### attr

[Benchmark](../../../modules/scene/benches/attr.cpp) · [Correctness tests](../../../modules/scene/tests/attr.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResolveStablePointIds/4096` | CPU | 9.49 µs | 275.1 ns | 9.49 µs | 431,751,129 |
| `ResolveStablePointIds/65536` | CPU | 152.76 µs | 5.60 µs | 152.73 µs | 429,020,457 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Attr.UnknownStridedFieldsAndStableIDs` | 38.97 µs | 1.52 µs |
| `Attr.ExactLargeClassAndIntensity` | 22.13 µs | 261.0 ns |
| `Attr.RejectMalformedColumnsAndAliasing` | 39.76 µs | 2.83 µs |

</details>

### calib

[Benchmark](../../../modules/scene/benches/calib.cpp) · [Correctness tests](../../../modules/scene/tests/calib.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FindCalibrationIntervals/4096` | CPU | 26.12 µs | 667.3 ns | 26.12 µs | 156,808,894 |
| `FindCalibrationIntervals/65536` | CPU | 407.03 µs | 38.08 µs | 406.98 µs | 161,010,914 |
| `ProjectBatch/65536` | CPU | 3.561 ms | 124.58 µs | 3.561 ms | 18,404,986 |
| `ProjectBatch/262144` | CPU | 12.525 ms | 443.35 µs | 12.525 ms | 20,929,749 |
| `ProjectRotated/262144` | CPU | 12.578 ms | 382.85 µs | 12.577 ms | 20,841,309 |
| `ProjectWithDepth/65536` | CPU | 3.920 ms | 277.56 µs | 3.920 ms | 16,719,719 |
| `ProjectWithDepth/262144` | CPU | 16.411 ms | 948.48 µs | 16.411 ms | 15,973,479 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Calib.VersionsGapsAndMetricChain` | 21.44 µs | 181.0 ns |
| `Calib.MovingRigAtLargeEpoch` | 14.83 µs | 160.0 ns |
| `Calib.PixelTransformAndVisibility` | 15.55 µs | 101.0 ns |
| `Calib.SignedCameraDepthAndInvalidEvidence` | 9.45 µs | 39.0 ns |

</details>

### clock

[Benchmark](../../../modules/scene/benches/clock.cpp) · [Correctness tests](../../../modules/scene/tests/clock.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `StampVideoTicks/4096` | CPU | 95.52 µs | 2.42 µs | 95.62 µs | 42,882,302 |
| `StampVideoTicks/65536` | CPU | 1.573 ms | 46.67 µs | 1.573 ms | 41,669,362 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Clock.RationalTimeWithoutFrameDrift` | 6.11 µs | 40.0 ns |
| `Clock.ExtremesBeforeAndAfterOffset` | 11.74 µs | 141.0 ns |

</details>

### cloud

[Benchmark](../../../modules/scene/benches/cloud.cpp) · [Correctness tests](../../../modules/scene/tests/cloud.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ScanPoints/64` | CPU | 1.83 µs | 9.9 ns | 1.83 µs | 35,032,794 |
| `ScanPoints/4096` | CPU | 109.35 µs | 7.23 µs | 109.34 µs | 37,457,099 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Cloud.OverlappingSweepsPreserveEverySource` | 82.38 µs | 20.32 µs |
| `Cloud.SeparateMissingNonfiniteFilteredAndOutside` | 8.01 µs | 643.0 ns |
| `Cloud.BoundedBlocksAndCancellation` | 18.515 ms | 555.02 µs |

</details>

### depth

[Benchmark](../../../modules/scene/benches/depth.cpp) · [Correctness tests](../../../modules/scene/tests/depth.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DecodeDepthMeters/256` | CPU | 1.398 ms | 45.06 µs | 1.397 ms | 46,892,493 |
| `DecodeDepthMeters/1024` | CPU | 25.799 ms | 626.94 µs | 25.800 ms | 40,643,817 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Depth.UnitsValidityAndAbsolutePixelCoordinates` | 29.74 µs | 712.0 ns |
| `Depth.RelativeAndStereo` | 25.69 µs | 3.22 µs |
| `Depth.ZBufferOcclusionAndMissingTarget` | 32.03 µs | 4.10 µs |

</details>

### mesh

[Benchmark](../../../modules/scene/benches/mesh.cpp) · [Correctness tests](../../../modules/scene/tests/mesh.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SampleTriangle/4096` | CPU | 322.63 µs | 23.18 µs | 322.95 µs | 12,695,544 |
| `SampleTriangle/65536` | CPU | 5.265 ms | 112.79 µs | 5.265 ms | 12,447,116 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Mesh.OriginalFacesAndPerCornerUV` | 26.22 µs | 602.0 ns |
| `Mesh.LossAndSharedTargets` | 43.28 µs | 1.02 µs |
| `Mesh.InvalidAttachments` | 20.21 µs | 943.0 ns |

</details>

### sensor

[Benchmark](../../../modules/scene/benches/sensor.cpp) · [Correctness tests](../../../modules/scene/tests/sensor.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `OrderSensorRecords/4096` | CPU | 227.55 µs | 20.40 µs | 227.53 µs | 18,000,289 |
| `OrderSensorRecords/65536` | CPU | 6.129 ms | 428.83 µs | 6.129 ms | 10,692,302 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Sensor.PreserveSourceAndResolveDuplicates` | 14.87 µs | 1.27 µs |
| `Sensor.EmptyAndMalformedStreams` | 20.08 µs | 1.71 µs |

</details>

### sync

[Benchmark](../../../modules/scene/benches/sync.cpp) · [Correctness tests](../../../modules/scene/tests/sync.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MatchCameraTicks/4096` | CPU | 362.86 µs | 18.92 µs | 362.84 µs | 11,288,039 |
| `MatchCameraTicks/65536` | CPU | 10.996 ms | 1.478 ms | 11.000 ms | 5,959,886 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Sync.OffsetToleranceCutsAndMissingViews` | 35.00 µs | 10.0 ns |
| `Sync.IrregularStreamAgainstEnumeration` | 10.266 ms | 510.81 µs |
| `Sync.RigIdentity` | 62.28 µs | 6.35 µs |

</details>

### volume

[Benchmark](../../../modules/scene/benches/volume.cpp) · [Correctness tests](../../../modules/scene/tests/volume.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `BorrowVolumeSections/4096` | CPU | 905.84 µs | 132.35 µs | 905.79 µs | 4,521,758 |
| `BorrowVolumeSections/65536` | CPU | 13.916 ms | 1.926 ms | 13.917 ms | 4,709,355 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Volume.PhysicalSectionsPreserveStridesAndChannels` | 29.11 µs | 180.0 ns |
| `Volume.SparseThreeStateSectionsAcrossAllAxes` | 31.10 µs | 5.09 µs |
| `Volume.LinearFieldAndUnknownSupport` | 29.01 µs | 5.46 µs |
| `Volume.SparseHugeGridDoesNotRequireDenseStorage` | 8.35 µs | 210.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)
