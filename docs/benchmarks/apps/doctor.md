# doctor · workflows

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**8 file pairs · 18 kernel cases · 28 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>baseline.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/doctor/benches/baseline.cpp) · [Tests](../../../apps/doctor/tests/baseline.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CompareViolations/1024` | cpu | 1.597 ms | 93.840 µs | 1.608 ms | 641,028.4 |
| `CompareViolations/16384` | cpu | 38.978 ms | 2.143 ms | 38.978 ms | 420,334.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Baseline.OnlyNewBoxFailsAcrossRevisions` | 32.872 µs | 691.000 ns |
| `Baseline.MultiplicityAndTruncationAreExplicit` | 16.411 µs | 30.000 ns |
| `Baseline.NeverCompareDifferentScopesPoliciesOrChecks` | 19.637 µs | 451.000 ns |
| `Baseline.InterruptedCheckCannotClearExistingIssue` | 10.509 µs | 360.000 ns |

</details>

<details>
<summary>files.cpp · 4 kernels · 5 scenarios</summary>

[Benchmark](../../../apps/doctor/benches/files.cpp) · [Tests](../../../apps/doctor/tests/files.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CheckPng/32/0` | cpu | 6.356 µs | 707.954 ns | 6.356 µs | 161,100,310.7 |
| `CheckPng/512/0` | cpu | 840.804 µs | 5.348 µs | 840.854 µs | 311,777,933.5 |
| `CheckPng/32/1` | cpu | 7.896 µs | 615.482 ns | 7.895 µs | 129,693,465.2 |
| `CheckPng/512/1` | cpu | 912.235 µs | 35.618 µs | 912.260 µs | 287,364,549.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Files.TruncatedMiddleResourceDoesNotHideLaterProblems` | 132.370 µs | 12.674 µs |
| `Files.SidecarsKeepUnboundOrphansAndEmptyLabelsSeparate` | 44.694 µs | 2.464 µs |
| `Files.RequireTheDeclaredTaskAndPositiveEvidence` | 10.430 µs | 862.000 ns |
| `Files.LargeTiffFitsAWindowBudgetAndLeavesInputUntouched` | 2.878 ms | 4.620 µs |
| `Files.MatchedSidecarsRetainSpecificFailureReasons` | 94.568 µs | 1.133 µs |

</details>

<details>
<summary>labels.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/doctor/benches/labels.cpp) · [Tests](../../../apps/doctor/tests/labels.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `AuditMissingLabels/4096` | cpu | 432.249 µs | 36.407 µs | 432.242 µs | 9,476,028.4 |
| `AuditMissingLabels/65536` | cpu | 21.899 ms | 677.835 µs | 21.918 ms | 2,992,631.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Labels.MissingBlankAndConfirmedNegativeAreDistinct` | 73.569 µs | 2.305 µs |
| `Labels.UnsortedRepeatedAndForeignClassesKeepObjectIdentity` | 59.984 µs | 4.259 µs |
| `Labels.OnlyIntersectingPositiveContradictsScopedNegative` | 19.106 µs | 100.000 ns |
| `Labels.SeparateDocumentsDoNotShareNegativeEvidence` | 38.803 µs | 1.573 µs |

</details>

<details>
<summary>leaks.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/doctor/benches/leaks.cpp) · [Tests](../../../apps/doctor/tests/leaks.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `AuditUniqueCopies/4096` | cpu | 122.218 µs | 3.321 µs | 122.210 µs | 33,513,896.5 |
| `AuditUniqueCopies/65536` | cpu | 3.558 ms | 120.664 µs | 3.558 ms | 18,419,404.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Leaks.ByteEqualitySeparatesHashCollisionsAndCandidates` | 24.356 µs | 1.363 µs |
| `Leaks.MissingEvidenceCannotAccuseTwoDifferentKnownPayloads` | 8.196 µs | 371.000 ns |
| `Leaks.CropWitnessAndFrozenHoldoutRemainUnchanged` | 79.139 µs | 2.465 µs |
| `Leaks.TruncatedProviderCannotCertifySuccess` | 17.352 µs | 190.000 ns |

</details>

<details>
<summary>repair.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/doctor/benches/repair.cpp) · [Tests](../../../apps/doctor/tests/repair.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PreviewClipping/4096` | cpu | 221.245 µs | 7.646 µs | 221.216 µs | 18,513,397.5 |
| `PreviewClipping/65536` | cpu | 3.566 ms | 145.641 µs | 3.566 ms | 18,375,914.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Repair.PartialClipNeverMutatesAndTouchingNeedsReview` | 24.286 µs | 271.000 ns |
| `Repair.OnlyIdenticalAssignmentsCanBeCollapsed` | 70.533 µs | 9.488 µs |
| `Repair.QueueKeepsBothEndpointsAndUnboundEvidence` | 21.871 µs | 451.000 ns |

</details>

<details>
<summary>report.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/doctor/benches/report.cpp) · [Tests](../../../apps/doctor/tests/report.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CapViolationWitnesses/4096` | cpu | 128.509 µs | 2.632 µs | 128.495 µs | 31,873,376.4 |
| `CapViolationWitnesses/65536` | cpu | 2.220 ms | 258.747 µs | 2.220 ms | 29,526,861.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Report.CountsSurviveWitnessLimits` | 6.493 µs | 181.000 ns |
| `Report.PolicyAndStableGrouping` | 15.980 µs | 370.000 ns |
| `Report.CancelledRunCannotPass` | 8.847 µs | 181.000 ns |

</details>

<details>
<summary>shapes.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/doctor/benches/shapes.cpp) · [Tests](../../../apps/doctor/tests/shapes.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `InspectDisjointBoxes/1024` | cpu | 67.048 µs | 6.391 µs | 67.042 µs | 15,272,713.8 |
| `InspectDisjointBoxes/16384` | cpu | 1.228 ms | 173.006 µs | 1.228 ms | 13,344,294.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Shapes.MalformedMiddleAndExactDuplicateWitness` | 30.047 µs | 370.000 ns |
| `Shapes.OriginalMaskOccupancyAndInvalidCuboid` | 36.970 µs | 3.407 µs |

</details>

<details>
<summary>spatial.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/doctor/benches/spatial.cpp) · [Tests](../../../apps/doctor/tests/spatial.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `FindNonfinitePoints/65536` | cpu | 104.178 µs | 6.182 µs | 104.170 µs | 629,077,058.5 |
| `FindNonfinitePoints/1048576` | cpu | 3.150 ms | 327.200 µs | 3.150 ms | 332,901,014.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Spatial.NonfiniteUsesSourceIndexAcrossBlocks` | 150.975 µs | 10.751 µs |
| `Spatial.GapsStaleVersionsAndUnitsAreIndependent` | 19.266 µs | 702.000 ns |
| `Spatial.TrackCutsResetTheGap` | 9.648 µs | 251.000 ns |

</details>

## Earlier measurements
<!-- current:end -->

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/workflows.md) · [Component](../../../apps/doctor)

**8 file pairs · 18 Release cases · 28 Debug scenarios**

File and label audits, spatial checks, baseline differences and repair planning. Repairs remain proposals.

## Measurements

[baseline](#baseline) · [files](#files) · [labels](#labels) · [leaks](#leaks) · [repair](#repair) · [report](#report) · [shapes](#shapes) · [spatial](#spatial)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### baseline

[Benchmark](../../../apps/doctor/benches/baseline.cpp) · [Correctness tests](../../../apps/doctor/tests/baseline.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CompareViolations/1024` | CPU | 1.534 ms | 43.28 µs | 1.560 ms | 667,379 |
| `CompareViolations/16384` | CPU | 36.514 ms | 1.306 ms | 36.513 ms | 448,708 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Baseline.OnlyNewBoxFailsAcrossRevisions` | 30.71 µs | 1.68 µs |
| `Baseline.MultiplicityAndTruncationAreExplicit` | 14.51 µs | 631.0 ns |
| `Baseline.NeverCompareDifferentScopesPoliciesOrChecks` | 15.67 µs | 361.0 ns |
| `Baseline.InterruptedCheckCannotClearExistingIssue` | 9.23 µs | 522.0 ns |

</details>

### files

[Benchmark](../../../apps/doctor/benches/files.cpp) · [Correctness tests](../../../apps/doctor/tests/files.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CheckPng/32/0` | CPU | 6.17 µs | 277.8 ns | 6.17 µs | 166,061,026 |
| `CheckPng/512/0` | CPU | 800.03 µs | 51.95 µs | 802.99 µs | 327,669,740 |
| `CheckPng/32/1` | CPU | 7.46 µs | 379.7 ns | 7.46 µs | 137,327,359 |
| `CheckPng/512/1` | CPU | 953.09 µs | 124.71 µs | 960.00 µs | 275,045,317 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Files.TruncatedMiddleResourceDoesNotHideLaterProblems` | 121.14 µs | 6.19 µs |
| `Files.SidecarsKeepUnboundOrphansAndEmptyLabelsSeparate` | 35.34 µs | 1.03 µs |
| `Files.RequireTheDeclaredTaskAndPositiveEvidence` | 7.71 µs | 491.0 ns |
| `Files.LargeTiffFitsAWindowBudgetAndLeavesInputUntouched` | 2.238 ms | 11.14 µs |
| `Files.MatchedSidecarsRetainSpecificFailureReasons` | 77.85 µs | 3.07 µs |

</details>

### labels

[Benchmark](../../../apps/doctor/benches/labels.cpp) · [Correctness tests](../../../apps/doctor/tests/labels.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `AuditMissingLabels/4096` | CPU | 391.22 µs | 48.43 µs | 391.59 µs | 10,469,811 |
| `AuditMissingLabels/65536` | CPU | 23.648 ms | 873.91 µs | 23.647 ms | 2,771,362 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Labels.MissingBlankAndConfirmedNegativeAreDistinct` | 87.52 µs | 4.45 µs |
| `Labels.UnsortedRepeatedAndForeignClassesKeepObjectIdentity` | 55.18 µs | 8.57 µs |
| `Labels.OnlyIntersectingPositiveContradictsScopedNegative` | 14.85 µs | 862.0 ns |
| `Labels.SeparateDocumentsDoNotShareNegativeEvidence` | 29.91 µs | 360.0 ns |

</details>

### leaks

[Benchmark](../../../apps/doctor/benches/leaks.cpp) · [Correctness tests](../../../apps/doctor/tests/leaks.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `AuditUniqueCopies/4096` | CPU | 139.10 µs | 16.07 µs | 142.54 µs | 29,445,614 |
| `AuditUniqueCopies/65536` | CPU | 3.903 ms | 719.20 µs | 3.903 ms | 16,790,012 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Leaks.ByteEqualitySeparatesHashCollisionsAndCandidates` | 22.43 µs | 190.0 ns |
| `Leaks.MissingEvidenceCannotAccuseTwoDifferentKnownPayloads` | 6.95 µs | 191.0 ns |
| `Leaks.CropWitnessAndFrozenHoldoutRemainUnchanged` | 80.87 µs | 5.29 µs |
| `Leaks.TruncatedProviderCannotCertifySuccess` | 13.95 µs | 221.0 ns |

</details>

### repair

[Benchmark](../../../apps/doctor/benches/repair.cpp) · [Correctness tests](../../../apps/doctor/tests/repair.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PreviewClipping/4096` | CPU | 227.31 µs | 17.60 µs | 227.30 µs | 18,019,066 |
| `PreviewClipping/65536` | CPU | 3.825 ms | 266.51 µs | 3.826 ms | 17,131,984 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Repair.PartialClipNeverMutatesAndTouchingNeedsReview` | 21.18 µs | 20.0 ns |
| `Repair.OnlyIdenticalAssignmentsCanBeCollapsed` | 51.04 µs | 2.62 µs |
| `Repair.QueueKeepsBothEndpointsAndUnboundEvidence` | 20.90 µs | 1.19 µs |

</details>

### report

[Benchmark](../../../apps/doctor/benches/report.cpp) · [Correctness tests](../../../apps/doctor/tests/report.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CapViolationWitnesses/4096` | CPU | 135.39 µs | 7.66 µs | 136.48 µs | 30,252,369 |
| `CapViolationWitnesses/65536` | CPU | 2.145 ms | 117.56 µs | 2.145 ms | 30,551,893 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Report.CountsSurviveWitnessLimits` | 5.42 µs | 11.0 ns |
| `Report.PolicyAndStableGrouping` | 12.87 µs | 170.0 ns |
| `Report.CancelledRunCannotPass` | 7.71 µs | 150.0 ns |

</details>

### shapes

[Benchmark](../../../apps/doctor/benches/shapes.cpp) · [Correctness tests](../../../apps/doctor/tests/shapes.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `InspectDisjointBoxes/1024` | CPU | 65.31 µs | 10.43 µs | 65.76 µs | 15,678,233 |
| `InspectDisjointBoxes/16384` | CPU | 1.357 ms | 121.68 µs | 1.357 ms | 12,073,730 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Shapes.MalformedMiddleAndExactDuplicateWitness` | 26.32 µs | 2.54 µs |
| `Shapes.OriginalMaskOccupancyAndInvalidCuboid` | 37.64 µs | 1.44 µs |

</details>

### spatial

[Benchmark](../../../apps/doctor/benches/spatial.cpp) · [Correctness tests](../../../apps/doctor/tests/spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FindNonfinitePoints/65536` | CPU | 99.96 µs | 6.49 µs | 99.94 µs | 655,650,595 |
| `FindNonfinitePoints/1048576` | CPU | 3.101 ms | 259.14 µs | 3.101 ms | 338,151,321 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Spatial.NonfiniteUsesSourceIndexAcrossBlocks` | 139.60 µs | 1.0 ns |
| `Spatial.GapsStaleVersionsAndUnitsAreIndependent` | 19.23 µs | 3.08 µs |
| `Spatial.TrackCutsResetTheGap` | 9.02 µs | 541.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)
