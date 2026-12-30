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
| `CompareViolations/1024` | CPU | 1.583 ms | 55.02 µs | 1.591 ms | 646,754 |
| `CompareViolations/16384` | CPU | 38.277 ms | 211.39 µs | 38.288 ms | 428,037 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Baseline.OnlyNewBoxFailsAcrossRevisions` | 31.87 µs | 250.0 ns |
| `Baseline.MultiplicityAndTruncationAreExplicit` | 15.84 µs | 11.0 ns |
| `Baseline.NeverCompareDifferentScopesPoliciesOrChecks` | 18.52 µs | 40.0 ns |
| `Baseline.InterruptedCheckCannotClearExistingIssue` | 10.45 µs | 301.0 ns |

</details>

### files

[Benchmark](../../../apps/doctor/benches/files.cpp) · [Correctness tests](../../../apps/doctor/tests/files.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CheckPng/32/0` | CPU | 7.62 µs | 79.7 ns | 7.62 µs | 134,398,673 |
| `CheckPng/512/0` | CPU | 1.006 ms | 15.26 µs | 1.006 ms | 260,493,650 |
| `CheckPng/32/1` | CPU | 10.14 µs | 234.5 ns | 10.14 µs | 101,012,915 |
| `CheckPng/512/1` | CPU | 1.110 ms | 138.79 µs | 1.110 ms | 236,148,831 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Files.TruncatedMiddleResourceDoesNotHideLaterProblems` | 112.22 µs | 3.26 µs |
| `Files.SidecarsKeepUnboundOrphansAndEmptyLabelsSeparate` | 36.67 µs | 2.12 µs |
| `Files.RequireTheDeclaredTaskAndPositiveEvidence` | 8.51 µs | 391.0 ns |
| `Files.LargeTiffFitsAWindowBudgetAndLeavesInputUntouched` | 2.696 ms | 31.21 µs |
| `Files.MatchedSidecarsRetainSpecificFailureReasons` | 85.52 µs | 491.0 ns |

</details>

### labels

[Benchmark](../../../apps/doctor/benches/labels.cpp) · [Correctness tests](../../../apps/doctor/tests/labels.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `AuditMissingLabels/4096` | CPU | 403.22 µs | 61.19 µs | 403.20 µs | 10,158,263 |
| `AuditMissingLabels/65536` | CPU | 28.497 ms | 2.637 ms | 28.498 ms | 2,299,728 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Labels.MissingBlankAndConfirmedNegativeAreDistinct` | 70.53 µs | 4.53 µs |
| `Labels.UnsortedRepeatedAndForeignClassesKeepObjectIdentity` | 50.89 µs | 210.0 ns |
| `Labels.OnlyIntersectingPositiveContradictsScopedNegative` | 15.64 µs | 0.0 ns |
| `Labels.SeparateDocumentsDoNotShareNegativeEvidence` | 32.84 µs | 622.0 ns |

</details>

### leaks

[Benchmark](../../../apps/doctor/benches/leaks.cpp) · [Correctness tests](../../../apps/doctor/tests/leaks.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `AuditUniqueCopies/4096` | CPU | 163.87 µs | 7.61 µs | 163.86 µs | 24,995,832 |
| `AuditUniqueCopies/65536` | CPU | 4.195 ms | 301.14 µs | 4.195 ms | 15,623,073 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Leaks.ByteEqualitySeparatesHashCollisionsAndCandidates` | 24.05 µs | 1.16 µs |
| `Leaks.MissingEvidenceCannotAccuseTwoDifferentKnownPayloads` | 7.54 µs | 100.0 ns |
| `Leaks.CropWitnessAndFrozenHoldoutRemainUnchanged` | 84.60 µs | 1.88 µs |
| `Leaks.TruncatedProviderCannotCertifySuccess` | 15.63 µs | 81.0 ns |

</details>

### repair

[Benchmark](../../../apps/doctor/benches/repair.cpp) · [Correctness tests](../../../apps/doctor/tests/repair.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PreviewClipping/4096` | CPU | 286.88 µs | 8.69 µs | 286.86 µs | 14,277,539 |
| `PreviewClipping/65536` | CPU | 4.495 ms | 47.06 µs | 4.499 ms | 14,580,493 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Repair.PartialClipNeverMutatesAndTouchingNeedsReview` | 22.98 µs | 371.0 ns |
| `Repair.OnlyIdenticalAssignmentsCanBeCollapsed` | 59.15 µs | 4.59 µs |
| `Repair.QueueKeepsBothEndpointsAndUnboundEvidence` | 20.88 µs | 61.0 ns |

</details>

### report

[Benchmark](../../../apps/doctor/benches/report.cpp) · [Correctness tests](../../../apps/doctor/tests/report.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CapViolationWitnesses/4096` | CPU | 162.87 µs | 2.98 µs | 162.85 µs | 25,149,120 |
| `CapViolationWitnesses/65536` | CPU | 2.554 ms | 112.37 µs | 2.557 ms | 25,662,455 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Report.CountsSurviveWitnessLimits` | 6.26 µs | 29.0 ns |
| `Report.PolicyAndStableGrouping` | 14.55 µs | 100.0 ns |
| `Report.CancelledRunCannotPass` | 8.92 µs | 471.0 ns |

</details>

### shapes

[Benchmark](../../../apps/doctor/benches/shapes.cpp) · [Correctness tests](../../../apps/doctor/tests/shapes.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `InspectDisjointBoxes/1024` | CPU | 78.45 µs | 3.34 µs | 78.44 µs | 13,052,715 |
| `InspectDisjointBoxes/16384` | CPU | 1.671 ms | 66.61 µs | 1.671 ms | 9,804,211 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Shapes.MalformedMiddleAndExactDuplicateWitness` | 27.60 µs | 2.13 µs |
| `Shapes.OriginalMaskOccupancyAndInvalidCuboid` | 34.41 µs | 2.10 µs |

</details>

### spatial

[Benchmark](../../../apps/doctor/benches/spatial.cpp) · [Correctness tests](../../../apps/doctor/tests/spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FindNonfinitePoints/65536` | CPU | 158.48 µs | 4.84 µs | 158.45 µs | 413,536,156 |
| `FindNonfinitePoints/1048576` | CPU | 3.607 ms | 101.38 µs | 3.611 ms | 290,698,500 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Spatial.NonfiniteUsesSourceIndexAcrossBlocks` | 151.07 µs | 541.0 ns |
| `Spatial.GapsStaleVersionsAndUnitsAreIndependent` | 18.90 µs | 721.0 ns |
| `Spatial.TrackCutsResetTheGap` | 9.77 µs | 190.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)
