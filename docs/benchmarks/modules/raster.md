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
| `CheckFractionalCoverage/4096` | cpu | 375.419 µs | 11.275 µs | 375.391 µs | 10,910,470.5 |
| `CheckFractionalCoverage/65536` | cpu | 5.837 ms | 278.113 µs | 5.837 ms | 11,227,068.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Audit.FractionalErrorsAndClippingAreIndependent` | 196.912 µs | 762.000 ns |
| `Audit.ClippingSplitsShellAndSamplingDeletesOneIsland` | 313.061 µs | 3.347 µs |
| `Audit.FilledHoleAndEqualAreaDisplacement` | 219.945 µs | 20.000 ns |
| `Audit.EmptyAndExactRegions` | 107.823 µs | 221.000 ns |
| `Audit.PreservesSmallLossBesideVeryLargeClippedArea` | 176.864 µs | 481.000 ns |
| `Audit.ErrorsPropagateWithoutRepair` | 51.617 µs | 661.000 ns |

</details>

<details>
<summary>contours.cpp · 2 kernels · 7 scenarios</summary>

[Benchmark](../../../modules/raster/benches/contours.cpp) · [Tests](../../../modules/raster/tests/contours.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `TraceIslands/1024` | cpu | 211.428 µs | 806.326 ns | 211.409 µs | 4,843,259.3 |
| `TraceIslands/16384` | cpu | 6.179 ms | 105.071 µs | 6.183 ms | 2,651,537.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Contours.SparseFullWidthAndDistantRowsUseOnlyCorners` | 81.564 µs | 1.323 µs |
| `Contours.NestedIslandHolesAndTileSeams` | 367.554 µs | 6.232 µs |
| `Contours.DiagonalContactsDependOnForegroundConnectivity` | 66.005 µs | 5.791 µs |
| `Contours.DenseSignedStridesOnlyInspectRequestedPixels` | 38.713 µs | 611.000 ns |
| `Contours.RejectVolumeInvalidWindowsAndCancellation` | 18.765 µs | 550.000 ns |
| `Contours.AllThreeByThreePatternsAndSeededGrids` | 47.601 ms | 454.258 µs |
| `Contours.CheckerboardHonorsLimitsBeforeUnboundedOutput` | 152.121 ms | 4.178 ms |

</details>

<details>
<summary>fill.cpp · 3 kernels · 7 scenarios</summary>

[Benchmark](../../../modules/raster/benches/fill.cpp) · [Tests](../../../modules/raster/tests/fill.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `FillRectangle/64` | cpu | 728.446 ns | 20.713 ns | 728.377 ns | 87,858,220.3 |
| `FillRectangle/4096` | cpu | 27.351 µs | 194.746 ns | 27.349 µs | 149,756,524.5 |
| `FillRectangle/65536` | cpu | 479.413 µs | 9.874 µs | 479.388 µs | 136,700,472.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Fill.HalfOpenTiesHolesAndReversedWinding` | 49.294 µs | 612.000 ns |
| `Fill.DiagonalTiesAndAdjacentFloatingValues` | 65.384 µs | 161.000 ns |
| `Fill.PreparedWindowsRetainGlobalIndicesAndIndependentOverlap` | 62.347 µs | 181.000 ns |
| `Fill.SparseExtremesAndNarrowGap` | 58.290 µs | 40.000 ns |
| `Fill.ExactSignsRecoverCentersLostInInterpolation` | 2.331 ms | 94.448 µs |
| `Fill.RejectInvalidGeometryWindowsBudgetsAndCancellation` | 96.342 µs | 5.500 µs |
| `Fill.CompareClippedBatchesToIndependentPointQueries` | 36.084 ms | 1.806 ms |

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
