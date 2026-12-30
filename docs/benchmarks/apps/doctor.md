# doctor · workflows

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
