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
| `CompareViolations/1024` | cpu | 1.671 ms | 144.553 µs | 1.671 ms | 612,644.9 |
| `CompareViolations/16384` | cpu | 35.929 ms | 438.515 µs | 35.929 ms | 456,009.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Baseline.OnlyNewBoxFailsAcrossRevisions` | 25.058 µs | 181.000 ns |
| `Baseline.MultiplicityAndTruncationAreExplicit` | 12.293 µs | 321.000 ns |
| `Baseline.NeverCompareDifferentScopesPoliciesOrChecks` | 14.447 µs | 321.000 ns |
| `Baseline.InterruptedCheckCannotClearExistingIssue` | 8.276 µs | 602.000 ns |

</details>

<details>
<summary>files.cpp · 4 kernels · 5 scenarios</summary>

[Benchmark](../../../apps/doctor/benches/files.cpp) · [Tests](../../../apps/doctor/tests/files.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CheckPng/32/0` | cpu | 5.893 µs | 402.494 ns | 5.892 µs | 173,774,420.0 |
| `CheckPng/512/0` | cpu | 869.442 µs | 22.100 µs | 869.438 µs | 301,508,159.5 |
| `CheckPng/32/1` | cpu | 7.573 µs | 538.022 ns | 7.573 µs | 135,210,754.2 |
| `CheckPng/512/1` | cpu | 920.090 µs | 44.862 µs | 920.097 µs | 284,911,340.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Files.TruncatedMiddleResourceDoesNotHideLaterProblems` | 91.372 µs | 2.936 µs |
| `Files.SidecarsKeepUnboundOrphansAndEmptyLabelsSeparate` | 27.432 µs | 491.000 ns |
| `Files.RequireTheDeclaredTaskAndPositiveEvidence` | 6.492 µs | 220.000 ns |
| `Files.LargeTiffFitsAWindowBudgetAndLeavesInputUntouched` | 2.253 ms | 7.494 µs |
| `Files.MatchedSidecarsRetainSpecificFailureReasons` | 68.058 µs | 211.000 ns |

</details>

<details>
<summary>labels.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/doctor/benches/labels.cpp) · [Tests](../../../apps/doctor/tests/labels.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `AuditMissingLabels/4096` | cpu | 374.646 µs | 25.818 µs | 374.614 µs | 10,932,977.7 |
| `AuditMissingLabels/65536` | cpu | 23.820 ms | 1.099 ms | 23.821 ms | 2,751,290.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Labels.MissingBlankAndConfirmedNegativeAreDistinct` | 62.979 µs | 3.025 µs |
| `Labels.UnsortedRepeatedAndForeignClassesKeepObjectIdentity` | 42.711 µs | 50.000 ns |
| `Labels.OnlyIntersectingPositiveContradictsScopedNegative` | 13.104 µs | 290.000 ns |
| `Labels.SeparateDocumentsDoNotShareNegativeEvidence` | 27.111 µs | 70.000 ns |

</details>

<details>
<summary>leaks.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/doctor/benches/leaks.cpp) · [Tests](../../../apps/doctor/tests/leaks.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `AuditUniqueCopies/4096` | cpu | 112.584 µs | 1.358 µs | 112.576 µs | 36,381,650.0 |
| `AuditUniqueCopies/65536` | cpu | 4.072 ms | 926.778 µs | 4.072 ms | 16,093,917.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Leaks.ByteEqualitySeparatesHashCollisionsAndCandidates` | 18.154 µs | 20.000 ns |
| `Leaks.MissingEvidenceCannotAccuseTwoDifferentKnownPayloads` | 5.891 µs | 140.000 ns |
| `Leaks.CropWitnessAndFrozenHoldoutRemainUnchanged` | 65.613 µs | 190.000 ns |
| `Leaks.TruncatedProviderCannotCertifySuccess` | 12.934 µs | 11.000 ns |

</details>

<details>
<summary>repair.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/doctor/benches/repair.cpp) · [Tests](../../../apps/doctor/tests/repair.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PreviewClipping/4096` | cpu | 215.925 µs | 10.859 µs | 215.910 µs | 18,969,541.1 |
| `PreviewClipping/65536` | cpu | 3.671 ms | 399.656 µs | 3.674 ms | 17,851,023.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Repair.PartialClipNeverMutatesAndTouchingNeedsReview` | 20.017 µs | 441.000 ns |
| `Repair.OnlyIdenticalAssignmentsCanBeCollapsed` | 43.793 µs | 962.000 ns |
| `Repair.QueueKeepsBothEndpointsAndUnboundEvidence` | 18.024 µs | 371.000 ns |

</details>

<details>
<summary>report.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/doctor/benches/report.cpp) · [Tests](../../../apps/doctor/tests/report.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CapViolationWitnesses/4096` | cpu | 131.550 µs | 13.200 µs | 131.532 µs | 31,136,452.1 |
| `CapViolationWitnesses/65536` | cpu | 1.986 ms | 21.022 µs | 1.986 ms | 32,995,411.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Report.CountsSurviveWitnessLimits` | 4.859 µs | 30.000 ns |
| `Report.PolicyAndStableGrouping` | 12.023 µs | 50.000 ns |
| `Report.CancelledRunCannotPass` | 6.392 µs | 70.000 ns |

</details>

<details>
<summary>shapes.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/doctor/benches/shapes.cpp) · [Tests](../../../apps/doctor/tests/shapes.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `InspectDisjointBoxes/1024` | cpu | 58.742 µs | 5.782 µs | 58.737 µs | 17,432,246.3 |
| `InspectDisjointBoxes/16384` | cpu | 1.334 ms | 28.321 µs | 1.334 ms | 12,285,268.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Shapes.MalformedMiddleAndExactDuplicateWitness` | 21.761 µs | 490.000 ns |
| `Shapes.OriginalMaskOccupancyAndInvalidCuboid` | 30.617 µs | 1.622 µs |

</details>

<details>
<summary>spatial.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/doctor/benches/spatial.cpp) · [Tests](../../../apps/doctor/tests/spatial.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `FindNonfinitePoints/65536` | cpu | 96.368 µs | 3.533 µs | 96.350 µs | 680,057,016.1 |
| `FindNonfinitePoints/1048576` | cpu | 3.248 ms | 424.341 µs | 3.247 ms | 322,880,840.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Spatial.NonfiniteUsesSourceIndexAcrossBlocks` | 104.687 µs | 332.000 ns |
| `Spatial.GapsStaleVersionsAndUnitsAreIndependent` | 15.239 µs | 431.000 ns |
| `Spatial.TrackCutsResetTheGap` | 7.535 µs | 51.000 ns |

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
