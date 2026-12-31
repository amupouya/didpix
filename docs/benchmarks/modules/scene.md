# scene · modules

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**9 file pairs · 23 kernel cases · 27 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>attr.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/scene/benches/attr.cpp) · [Tests](../../../modules/scene/tests/attr.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ResolveStablePointIds/4096` | cpu | 10.645 µs | 619.746 ns | 10.644 µs | 384,784,797.2 |
| `ResolveStablePointIds/65536` | cpu | 161.210 µs | 3.210 µs | 161.212 µs | 406,526,654.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Attr.UnknownStridedFieldsAndStableIDs` | 34.946 µs | 71.000 ns |
| `Attr.ExactLargeClassAndIntensity` | 20.228 µs | 190.000 ns |
| `Attr.RejectMalformedColumnsAndAliasing` | 37.010 µs | 90.000 ns |

</details>

<details>
<summary>calib.cpp · 7 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/scene/benches/calib.cpp) · [Tests](../../../modules/scene/tests/calib.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `FindCalibrationIntervals/4096` | cpu | 28.419 µs | 1.617 µs | 28.629 µs | 144,127,330.4 |
| `FindCalibrationIntervals/65536` | cpu | 445.375 µs | 6.583 µs | 447.603 µs | 147,148,043.0 |
| `ProjectBatch/65536` | cpu | 4.114 ms | 53.698 µs | 4.114 ms | 15,928,736.8 |
| `ProjectBatch/262144` | cpu | 15.767 ms | 484.972 µs | 15.767 ms | 16,626,464.8 |
| `ProjectRotated/262144` | cpu | 15.634 ms | 548.311 µs | 15.781 ms | 16,767,932.2 |
| `ProjectWithDepth/65536` | cpu | 4.641 ms | 194.633 µs | 4.698 ms | 14,122,382.5 |
| `ProjectWithDepth/262144` | cpu | 18.256 ms | 614.176 µs | 18.256 ms | 14,359,395.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Calib.VersionsGapsAndMetricChain` | 27.482 µs | 150.000 ns |
| `Calib.MovingRigAtLargeEpoch` | 18.865 µs | 80.000 ns |
| `Calib.PixelTransformAndVisibility` | 20.770 µs | 181.000 ns |
| `Calib.SignedCameraDepthAndInvalidEvidence` | 11.692 µs | 131.000 ns |

</details>

<details>
<summary>clock.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/scene/benches/clock.cpp) · [Tests](../../../modules/scene/tests/clock.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `StampVideoTicks/4096` | cpu | 106.450 µs | 4.559 µs | 107.218 µs | 38,478,067.8 |
| `StampVideoTicks/65536` | cpu | 1.795 ms | 62.946 µs | 1.821 ms | 36,513,335.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Clock.RationalTimeWithoutFrameDrift` | 7.925 µs | 321.000 ns |
| `Clock.ExtremesBeforeAndAfterOffset` | 15.129 µs | 211.000 ns |

</details>

<details>
<summary>cloud.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/scene/benches/cloud.cpp) · [Tests](../../../modules/scene/tests/cloud.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ScanPoints/64` | cpu | 2.048 µs | 132.022 ns | 2.077 µs | 31,254,915.4 |
| `ScanPoints/4096` | cpu | 130.153 µs | 7.715 µs | 130.356 µs | 31,470,701.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Cloud.OverlappingSweepsPreserveEverySource` | 65.072 µs | 190.000 ns |
| `Cloud.SeparateMissingNonfiniteFilteredAndOutside` | 8.356 µs | 81.000 ns |
| `Cloud.BoundedBlocksAndCancellation` | 20.826 ms | 181.653 µs |

</details>

<details>
<summary>depth.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/scene/benches/depth.cpp) · [Tests](../../../modules/scene/tests/depth.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DecodeDepthMeters/256` | cpu | 1.495 ms | 55.236 µs | 1.498 ms | 43,823,851.3 |
| `DecodeDepthMeters/1024` | cpu | 24.580 ms | 1.085 ms | 24.817 ms | 42,660,419.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Depth.UnitsValidityAndAbsolutePixelCoordinates` | 25.418 µs | 81.000 ns |
| `Depth.RelativeAndStereo` | 23.304 µs | 10.000 ns |
| `Depth.ZBufferOcclusionAndMissingTarget` | 28.924 µs | 30.000 ns |

</details>

<details>
<summary>mesh.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/scene/benches/mesh.cpp) · [Tests](../../../modules/scene/tests/mesh.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SampleTriangle/4096` | cpu | 341.352 µs | 42.565 µs | 341.334 µs | 11,999,353.0 |
| `SampleTriangle/65536` | cpu | 5.872 ms | 158.775 µs | 5.872 ms | 11,161,145.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Mesh.OriginalFacesAndPerCornerUV` | 30.247 µs | 70.000 ns |
| `Mesh.LossAndSharedTargets` | 52.830 µs | 50.000 ns |
| `Mesh.InvalidAttachments` | 24.877 µs | 391.000 ns |

</details>

<details>
<summary>sensor.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/scene/benches/sensor.cpp) · [Tests](../../../modules/scene/tests/sensor.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `OrderSensorRecords/4096` | cpu | 248.160 µs | 16.792 µs | 248.166 µs | 16,505,485.5 |
| `OrderSensorRecords/65536` | cpu | 9.650 ms | 1.693 ms | 9.669 ms | 6,791,544.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Sensor.PreserveSourceAndResolveDuplicates` | 11.141 µs | 371.000 ns |
| `Sensor.EmptyAndMalformedStreams` | 15.719 µs | 420.000 ns |

</details>

<details>
<summary>sync.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/scene/benches/sync.cpp) · [Tests](../../../modules/scene/tests/sync.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MatchCameraTicks/4096` | cpu | 430.281 µs | 18.295 µs | 430.268 µs | 9,519,360.0 |
| `MatchCameraTicks/65536` | cpu | 11.379 ms | 772.703 µs | 11.379 ms | 5,759,603.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Sync.OffsetToleranceCutsAndMissingViews` | 44.343 µs | 40.000 ns |
| `Sync.IrregularStreamAgainstEnumeration` | 12.104 ms | 384.046 µs |
| `Sync.RigIdentity` | 41.238 µs | 1.583 µs |

</details>

<details>
<summary>volume.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/scene/benches/volume.cpp) · [Tests](../../../modules/scene/tests/volume.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `BorrowVolumeSections/4096` | cpu | 990.949 µs | 74.594 µs | 990.955 µs | 4,133,410.5 |
| `BorrowVolumeSections/65536` | cpu | 17.635 ms | 1.549 ms | 17.635 ms | 3,716,169.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Volume.PhysicalSectionsPreserveStridesAndChannels` | 23.735 µs | 532.000 ns |
| `Volume.SparseThreeStateSectionsAcrossAllAxes` | 25.959 µs | 301.000 ns |
| `Volume.LinearFieldAndUnknownSupport` | 24.496 µs | 100.000 ns |
| `Volume.SparseHugeGridDoesNotRequireDenseStorage` | 6.763 µs | 80.000 ns |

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
