# raster · modules

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**3 file pairs · 7 kernel cases · 20 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>audit.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/raster/benches/audit.cpp) · [Tests](../../../modules/raster/tests/audit.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CheckFractionalCoverage/4096` | cpu | 525.960 µs | 23.235 µs | 527.132 µs | 7,787,659.6 |
| `CheckFractionalCoverage/65536` | cpu | 7.256 ms | 62.793 µs | 7.310 ms | 9,032,015.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Audit.FractionalErrorsAndClippingAreIndependent` | 252.216 µs | 9.227 µs |
| `Audit.ClippingSplitsShellAndSamplingDeletesOneIsland` | 442.876 µs | 35.597 µs |
| `Audit.FilledHoleAndEqualAreaDisplacement` | 302.942 µs | 6.983 µs |
| `Audit.EmptyAndExactRegions` | 157.538 µs | 18.004 µs |
| `Audit.PreservesSmallLossBesideVeryLargeClippedArea` | 264.600 µs | 20.710 µs |
| `Audit.ErrorsPropagateWithoutRepair` | 86.343 µs | 8.155 µs |

</details>

<details>
<summary>contours.cpp · 2 kernels · 7 scenarios</summary>

[Benchmark](../../../modules/raster/benches/contours.cpp) · [Tests](../../../modules/raster/tests/contours.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `TraceIslands/1024` | cpu | 264.287 µs | 20.256 µs | 264.279 µs | 3,874,570.0 |
| `TraceIslands/16384` | cpu | 7.670 ms | 347.663 µs | 7.791 ms | 2,136,119.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Contours.SparseFullWidthAndDistantRowsUseOnlyCorners` | 94.699 µs | 5.701 µs |
| `Contours.NestedIslandHolesAndTileSeams` | 423.159 µs | 37.551 µs |
| `Contours.DiagonalContactsDependOnForegroundConnectivity` | 67.758 µs | 2.775 µs |
| `Contours.DenseSignedStridesOnlyInspectRequestedPixels` | 41.558 µs | 2.234 µs |
| `Contours.RejectVolumeInvalidWindowsAndCancellation` | 25.117 µs | 5.820 µs |
| `Contours.AllThreeByThreePatternsAndSeededGrids` | 57.466 ms | 2.189 ms |
| `Contours.CheckerboardHonorsLimitsBeforeUnboundedOutput` | 168.120 ms | 1.200 ms |

</details>

<details>
<summary>fill.cpp · 3 kernels · 7 scenarios</summary>

[Benchmark](../../../modules/raster/benches/fill.cpp) · [Tests](../../../modules/raster/tests/fill.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `FillRectangle/64` | cpu | 917.382 ns | 8.011 ns | 922.820 ns | 69,763,753.4 |
| `FillRectangle/4096` | cpu | 34.036 µs | 139.606 ns | 34.539 µs | 120,343,898.8 |
| `FillRectangle/65536` | cpu | 656.365 µs | 29.429 µs | 656.405 µs | 99,846,932.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Fill.HalfOpenTiesHolesAndReversedWinding` | 110.549 µs | 7.525 µs |
| `Fill.DiagonalTiesAndAdjacentFloatingValues` | 93.076 µs | 11.372 µs |
| `Fill.PreparedWindowsRetainGlobalIndicesAndIndependentOverlap` | 95.290 µs | 12.022 µs |
| `Fill.SparseExtremesAndNarrowGap` | 96.372 µs | 10.630 µs |
| `Fill.ExactSignsRecoverCentersLostInInterpolation` | 3.727 ms | 618.788 µs |
| `Fill.RejectInvalidGeometryWindowsBudgetsAndCancellation` | 153.479 µs | 29.787 µs |
| `Fill.CompareClippedBatchesToIndependentPointQueries` | 59.339 ms | 2.387 ms |

</details>

## Earlier measurements
<!-- current:end -->

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/masks.md) · [Component](../../../modules/raster)

**3 file pairs · 7 Release cases · 20 Debug scenarios**

Filling polygons, extracting contours and measuring conversion loss. Holes, boundaries and disconnected islands change the cost.

## Measurements

[audit](#audit) · [contours](#contours) · [fill](#fill)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### audit

[Benchmark](../../../modules/raster/benches/audit.cpp) · [Correctness tests](../../../modules/raster/tests/audit.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CheckFractionalCoverage/4096` | CPU | 378.93 µs | 17.59 µs | 379.12 µs | 10,809,411 |
| `CheckFractionalCoverage/65536` | CPU | 5.854 ms | 447.34 µs | 5.854 ms | 11,194,316 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Audit.FractionalErrorsAndClippingAreIndependent` | 269.39 µs | 100.0 ns |
| `Audit.ClippingSplitsShellAndSamplingDeletesOneIsland` | 402.24 µs | 19.88 µs |
| `Audit.FilledHoleAndEqualAreaDisplacement` | 283.93 µs | 3.76 µs |
| `Audit.EmptyAndExactRegions` | 153.71 µs | 18.86 µs |
| `Audit.PreservesSmallLossBesideVeryLargeClippedArea` | 222.40 µs | 1.82 µs |
| `Audit.ErrorsPropagateWithoutRepair` | 98.30 µs | 13.04 µs |

</details>

### contours

[Benchmark](../../../modules/raster/benches/contours.cpp) · [Correctness tests](../../../modules/raster/tests/contours.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `TraceIslands/1024` | CPU | 225.70 µs | 11.23 µs | 225.68 µs | 4,536,923 |
| `TraceIslands/16384` | CPU | 6.858 ms | 243.00 µs | 6.875 ms | 2,389,141 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Contours.SparseFullWidthAndDistantRowsUseOnlyCorners` | 110.00 µs | 10.86 µs |
| `Contours.NestedIslandHolesAndTileSeams` | 488.32 µs | 31.00 µs |
| `Contours.DiagonalContactsDependOnForegroundConnectivity` | 87.00 µs | 9.51 µs |
| `Contours.DenseSignedStridesOnlyInspectRequestedPixels` | 45.79 µs | 4.08 µs |
| `Contours.RejectVolumeInvalidWindowsAndCancellation` | 19.37 µs | 541.0 ns |
| `Contours.AllThreeByThreePatternsAndSeededGrids` | 59.593 ms | 5.562 ms |
| `Contours.CheckerboardHonorsLimitsBeforeUnboundedOutput` | 180.624 ms | 11.066 ms |

</details>

### fill

[Benchmark](../../../modules/raster/benches/fill.cpp) · [Correctness tests](../../../modules/raster/tests/fill.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FillRectangle/64` | CPU | 666.8 ns | 7.7 ns | 666.7 ns | 95,980,444 |
| `FillRectangle/4096` | CPU | 27.02 µs | 750.3 ns | 27.02 µs | 151,570,838 |
| `FillRectangle/65536` | CPU | 440.92 µs | 50.70 µs | 440.94 µs | 148,633,235 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Fill.HalfOpenTiesHolesAndReversedWinding` | 101.32 µs | 8.79 µs |
| `Fill.DiagonalTiesAndAdjacentFloatingValues` | 90.72 µs | 7.65 µs |
| `Fill.PreparedWindowsRetainGlobalIndicesAndIndependentOverlap` | 82.12 µs | 761.0 ns |
| `Fill.SparseExtremesAndNarrowGap` | 79.62 µs | 1.20 µs |
| `Fill.ExactSignsRecoverCentersLostInInterpolation` | 3.209 ms | 480.99 µs |
| `Fill.RejectInvalidGeometryWindowsBudgetsAndCancellation` | 104.83 µs | 2.76 µs |
| `Fill.CompareClippedBatchesToIndependentPointQueries` | 45.430 ms | 1.864 ms |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)
