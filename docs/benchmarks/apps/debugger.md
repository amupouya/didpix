# debugger · workflows

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/workflows.md) · [Component](../../../apps/debugger)

**12 file pairs · 27 Release cases · 33 Debug scenarios**

Captured traces, coordinate history and branch differences. The location of the first differing byte strongly affects the cost of computing exact statistics.

### One changed byte in 4,194,304

Both cases report the first index, one mismatch and the full finite count.
A zero prefix can advance the count directly. Once a difference occurs,
every remaining zero contributes a rounded update to the online mean.

```text
First byte           ████████████████████████    32.407 ms
Last byte            █                            0.627 ms
```

## Measurements

[branch](#branch) · [capture](#capture) · [case](#case) · [coords](#coords) · [diff](#diff) · [filter](#filter) · [object](#object) · [replay](#replay) · [report](#report) · [session](#session) · [spatial](#spatial) · [timeline](#timeline)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### branch

[Benchmark](../../../apps/debugger/benches/branch.cpp) · [Correctness tests](../../../apps/debugger/tests/branch.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FindDivergingBranch/65536` | CPU | 7.51 µs | 345.7 ns | 7.86 µs | 8,730,566,235 |
| `FindDivergingBranch/1048576` | CPU | 61.65 µs | 2.05 µs | 61.65 µs | 17,009,128,825 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Branch.KeepBothFirstDifferencesAndSuppressDownstreamMerge` | 240.16 µs | 7.23 µs |
| `Branch.MissingRootIsNotAnUnchangedCheckpoint` | 206.24 µs | 11.88 µs |
| `Branch.CompareSiblingRootsWithoutCountingUnrelatedPorts` | 72.32 µs | 181.0 ns |

</details>

### capture

[Benchmark](../../../apps/debugger/benches/capture.cpp) · [Correctness tests](../../../apps/debugger/tests/capture.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CapturePaddedPixels/512` | CPU | 24.15 µs | 2.22 µs | 24.14 µs | 10,856,537,829 |
| `CapturePaddedPixels/2048` | CPU | 1.228 ms | 265.46 µs | 1.229 ms | 3,414,279,429 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Capture.GatherStridedPixelsAndEvictWithoutErasingDecisions` | 36.73 µs | 972.0 ns |
| `Capture.CheckpointSelectionAndBroadcastBudgetPrecedeGather` | 44.48 µs | 251.0 ns |
| `Capture.CountDistinctObjectsAndDiscardRedactedGeometry` | 37.34 µs | 230.0 ns |

</details>

### case

[Benchmark](../../../apps/debugger/benches/case.cpp) · [Correctness tests](../../../apps/debugger/tests/case.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `IsolateFirstHalf/256` | CPU | 195.83 µs | 21.98 µs | 195.81 µs | 1,307,234 |
| `IsolateFirstHalf/4096` | CPU | 3.591 ms | 490.13 µs | 3.591 ms | 1,140,512 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Case.IntermediateOutputEliminatesSiblingAndDownstreamWork` | 190.78 µs | 4.57 µs |
| `Case.KeepAncestorsAndRejectMissingPort` | 231.78 µs | 772.0 ns |

</details>

### coords

[Benchmark](../../../apps/debugger/benches/coords.cpp) · [Correctness tests](../../../apps/debugger/tests/coords.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ComposeCropPath/256` | CPU | 9.49 µs | 110.9 ns | 9.50 µs | 26,989,755 |
| `ComposeCropPath/4096` | CPU | 239.90 µs | 13.16 µs | 239.91 µs | 17,073,611 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Coords.CroppedPixelsAreNeverReconstructed` | 49.48 µs | 1.19 µs |
| `Coords.InvertMirrorAndRejectDisconnectedPaths` | 38.71 µs | 250.0 ns |

</details>

### diff

[Benchmark](../../../apps/debugger/benches/diff.cpp) · [Correctness tests](../../../apps/debugger/tests/diff.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DiffTrace/1024` | CPU | 3.60 µs | 52.0 ns | 3.59 µs | 284,815,893 |
| `DiffTrace/65536` | CPU | 5.84 µs | 133.2 ns | 5.84 µs | 11,227,197,711 |
| `DiffTrace/4194304` | CPU | 626.72 µs | 97.85 µs | 626.72 µs | 6,692,516,964 |
| `DiffTraceEarly/65536` | CPU | 643.59 µs | 33.54 µs | 655.90 µs | 101,828,567 |
| `DiffTraceEarly/4194304` | CPU | 32.407 ms | 1.582 ms | 32.451 ms | 129,427,287 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Diff.ToleranceAndFirstLogicalMismatch` | 49.01 µs | 1.25 µs |
| `Diff.SameObjectCountDifferentGeometryAndRedaction` | 48.96 µs | 1.86 µs |
| `Diff.MissingPayloadMetadataDoesNotProveAChange` | 28.70 µs | 972.0 ns |
| `Diff.MissingDecisionDoesNotProveObjectLoss` | 44.63 µs | 6.11 µs |
| `Diff.UnknownDecisionIsNotAConfirmedMismatch` | 57.53 µs | 2.16 µs |
| `Diff.EqualOutputSizesDoNotHideDifferentSourceCrops` | 46.80 µs | 4.01 µs |

</details>

### filter

[Benchmark](../../../apps/debugger/benches/filter.cpp) · [Correctness tests](../../../apps/debugger/tests/filter.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ClassifyVisibilityDrops/4096` | CPU | 175.99 µs | 3.31 µs | 176.38 µs | 23,273,892 |
| `ClassifyVisibilityDrops/65536` | CPU | 2.614 ms | 186.08 µs | 2.736 ms | 25,070,250 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Filter.DistinguishIntentionalDropFromUnexpectedDropAtInclusiveThreshold` | 47.78 µs | 16.06 µs |
| `Filter.ReevaluateOneCropUnderTwoRules` | 42.69 µs | 7.24 µs |

</details>

### object

[Benchmark](../../../apps/debugger/benches/object.cpp) · [Correctness tests](../../../apps/debugger/tests/object.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `TraceObjectChanges/256` | CPU | 19.39 µs | 2.30 µs | 19.39 µs | 13,203,895 |
| `TraceObjectChanges/4096` | CPU | 598.70 µs | 102.79 µs | 598.77 µs | 6,841,477 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Object.FirstChangeOnEachBranchAndSeparateFirstDrop` | 60.05 µs | 3.10 µs |
| `Object.MissingPredecessorCannotEstablishCause` | 27.96 µs | 761.0 ns |
| `Object.OrphanedFinalRecordIsNotAProvenFirstCause` | 17.07 µs | 490.0 ns |
| `Object.SourceOnAnotherInputDoesNotEstablishCause` | 18.33 µs | 51.0 ns |

</details>

### replay

[Benchmark](../../../apps/debugger/benches/replay.cpp) · [Correctness tests](../../../apps/debugger/tests/replay.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReplayRecordedCrop/512` | CPU | 16.90 µs | 1.86 µs | 17.02 µs | 7,754,558,541 |
| `ReplayRecordedCrop/2048` | CPU | 1.130 ms | 179.25 µs | 1.130 ms | 1,856,658,206 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Replay.ExecuteRecordedCropOnRealProviderAndRefuseChangedPins` | 241.26 µs | 23.06 µs |
| `Replay.RefuseRecordingFromAnotherSource` | 20.21 µs | 702.0 ns |

</details>

### report

[Benchmark](../../../apps/debugger/benches/report.cpp) · [Correctness tests](../../../apps/debugger/tests/report.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CheckLastPixelRegression/65536` | CPU | 6.14 µs | 696.7 ns | 6.32 µs | 10,673,011,274 |
| `CheckLastPixelRegression/1048576` | CPU | 58.74 µs | 7.49 µs | 60.07 µs | 17,849,975,462 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Report.RegressionRequiresCompatiblePinsAndCompleteEvidence` | 141.65 µs | 15.98 µs |
| `Report.FinalCaptureDoesNotProveIntermediateCauses` | 7.42 µs | 20.0 ns |

</details>

### session

[Benchmark](../../../apps/debugger/benches/session.cpp) · [Correctness tests](../../../apps/debugger/tests/session.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResolveTraceSources/4096` | CPU | 199.44 µs | 27.87 µs | 199.42 µs | 20,537,682 |
| `ResolveTraceSources/65536` | CPU | 4.455 ms | 450.94 µs | 4.455 ms | 14,711,836 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Session.ResolveQualifiedSourcesAndCheckCalibration` | 18.78 µs | 672.0 ns |
| `Session.IndependentOfPortOrderAndRejectAmbiguity` | 19.39 µs | 70.0 ns |

</details>

### spatial

[Benchmark](../../../apps/debugger/benches/spatial.cpp) · [Correctness tests](../../../apps/debugger/tests/spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RecoverVoxelMembers/4096` | CPU | 387.08 µs | 68.52 µs | 387.16 µs | 10,581,735 |
| `RecoverVoxelMembers/65536` | CPU | 18.904 ms | 1.307 ms | 18.904 ms | 3,466,813 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Spatial.RecoverSparseContributorsWithoutMatchingUnrelatedSensors` | 38.40 µs | 3.07 µs |
| `Spatial.DistinguishRecordedTrackLossFromUncapturedFace` | 19.86 µs | 380.0 ns |

</details>

### timeline

[Benchmark](../../../apps/debugger/benches/timeline.cpp) · [Correctness tests](../../../apps/debugger/tests/timeline.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResolveTraceRoute/256` | CPU | 7.06 µs | 98.0 ns | 7.06 µs | 36,240,291 |
| `ResolveTraceRoute/4096` | CPU | 283.54 µs | 17.99 µs | 283.54 µs | 14,446,108 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Timeline.SelectOnlyRequestedBranchAndKeepUnknownCounts` | 34.35 µs | 110.0 ns |
| `Timeline.RetainChannelFormatAndExposeCheckedNumericViews` | 30.04 µs | 9.0 ns |
| `Timeline.OversizedBroadcastDoesNotAllocateItsLogicalPayload` | 16.08 µs | 11.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)
