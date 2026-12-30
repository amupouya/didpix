# debugger · workflows

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/workflows.md) · [Component](../../../apps/debugger)

**12 file pairs · 27 Release cases · 33 Debug scenarios**

Captured traces, coordinate history and branch differences. The location of the first differing byte strongly affects the cost of computing exact statistics.

### One changed byte in 4,194,304

Both cases report the first index, one mismatch and the full finite count.
A zero prefix can advance the count directly. Once a difference occurs,
every remaining zero contributes a rounded update to the online mean.

```text
First byte           ████████████████████████    29.839 ms
Last byte            █                            0.553 ms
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
| `FindDivergingBranch/65536` | CPU | 7.37 µs | 901.7 ns | 7.37 µs | 8,891,727,329 |
| `FindDivergingBranch/1048576` | CPU | 56.47 µs | 2.45 µs | 56.47 µs | 18,570,202,619 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Branch.KeepBothFirstDifferencesAndSuppressDownstreamMerge` | 253.32 µs | 6.67 µs |
| `Branch.MissingRootIsNotAnUnchangedCheckpoint` | 237.62 µs | 221.0 ns |
| `Branch.CompareSiblingRootsWithoutCountingUnrelatedPorts` | 83.56 µs | 792.0 ns |

</details>

### capture

[Benchmark](../../../apps/debugger/benches/capture.cpp) · [Correctness tests](../../../apps/debugger/tests/capture.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CapturePaddedPixels/512` | CPU | 27.24 µs | 1.89 µs | 27.24 µs | 9,623,395,006 |
| `CapturePaddedPixels/2048` | CPU | 1.078 ms | 32.53 µs | 1.078 ms | 3,890,777,854 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Capture.GatherStridedPixelsAndEvictWithoutErasingDecisions` | 42.47 µs | 511.0 ns |
| `Capture.CheckpointSelectionAndBroadcastBudgetPrecedeGather` | 47.87 µs | 562.0 ns |
| `Capture.CountDistinctObjectsAndDiscardRedactedGeometry` | 42.41 µs | 20.0 ns |

</details>

### case

[Benchmark](../../../apps/debugger/benches/case.cpp) · [Correctness tests](../../../apps/debugger/tests/case.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `IsolateFirstHalf/256` | CPU | 226.41 µs | 980.0 ns | 226.42 µs | 1,130,677 |
| `IsolateFirstHalf/4096` | CPU | 3.874 ms | 164.65 µs | 3.874 ms | 1,057,416 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Case.IntermediateOutputEliminatesSiblingAndDownstreamWork` | 207.46 µs | 6.90 µs |
| `Case.KeepAncestorsAndRejectMissingPort` | 263.96 µs | 702.0 ns |

</details>

### coords

[Benchmark](../../../apps/debugger/benches/coords.cpp) · [Correctness tests](../../../apps/debugger/tests/coords.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ComposeCropPath/256` | CPU | 11.72 µs | 431.4 ns | 11.72 µs | 21,841,267 |
| `ComposeCropPath/4096` | CPU | 258.06 µs | 5.79 µs | 258.05 µs | 15,872,552 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Coords.CroppedPixelsAreNeverReconstructed` | 55.24 µs | 250.0 ns |
| `Coords.InvertMirrorAndRejectDisconnectedPaths` | 45.57 µs | 170.0 ns |

</details>

### diff

[Benchmark](../../../apps/debugger/benches/diff.cpp) · [Correctness tests](../../../apps/debugger/tests/diff.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DiffTrace/1024` | CPU | 4.16 µs | 410.2 ns | 4.16 µs | 246,005,586 |
| `DiffTrace/65536` | CPU | 7.19 µs | 274.9 ns | 7.18 µs | 9,120,592,143 |
| `DiffTrace/4194304` | CPU | 552.52 µs | 9.48 µs | 552.50 µs | 7,591,256,799 |
| `DiffTraceEarly/65536` | CPU | 592.00 µs | 1.14 µs | 591.99 µs | 110,703,417 |
| `DiffTraceEarly/4194304` | CPU | 29.839 ms | 14.02 µs | 29.838 ms | 140,565,452 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Diff.ToleranceAndFirstLogicalMismatch` | 55.28 µs | 151.0 ns |
| `Diff.SameObjectCountDifferentGeometryAndRedaction` | 50.80 µs | 1.02 µs |
| `Diff.MissingPayloadMetadataDoesNotProveAChange` | 31.73 µs | 220.0 ns |
| `Diff.MissingDecisionDoesNotProveObjectLoss` | 40.90 µs | 812.0 ns |
| `Diff.UnknownDecisionIsNotAConfirmedMismatch` | 63.86 µs | 621.0 ns |
| `Diff.EqualOutputSizesDoNotHideDifferentSourceCrops` | 42.54 µs | 831.0 ns |

</details>

### filter

[Benchmark](../../../apps/debugger/benches/filter.cpp) · [Correctness tests](../../../apps/debugger/tests/filter.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ClassifyVisibilityDrops/4096` | CPU | 176.80 µs | 7.50 µs | 176.78 µs | 23,167,937 |
| `ClassifyVisibilityDrops/65536` | CPU | 2.774 ms | 89.94 µs | 2.774 ms | 23,628,645 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Filter.DistinguishIntentionalDropFromUnexpectedDropAtInclusiveThreshold` | 36.17 µs | 220.0 ns |
| `Filter.ReevaluateOneCropUnderTwoRules` | 41.18 µs | 1.23 µs |

</details>

### object

[Benchmark](../../../apps/debugger/benches/object.cpp) · [Correctness tests](../../../apps/debugger/tests/object.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `TraceObjectChanges/256` | CPU | 27.07 µs | 891.5 ns | 27.07 µs | 9,456,606 |
| `TraceObjectChanges/4096` | CPU | 532.13 µs | 20.54 µs | 532.18 µs | 7,697,306 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Object.FirstChangeOnEachBranchAndSeparateFirstDrop` | 65.14 µs | 270.0 ns |
| `Object.MissingPredecessorCannotEstablishCause` | 31.38 µs | 0.0 ns |
| `Object.OrphanedFinalRecordIsNotAProvenFirstCause` | 19.60 µs | 60.0 ns |
| `Object.SourceOnAnotherInputDoesNotEstablishCause` | 20.67 µs | 60.0 ns |

</details>

### replay

[Benchmark](../../../apps/debugger/benches/replay.cpp) · [Correctness tests](../../../apps/debugger/tests/replay.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReplayRecordedCrop/512` | CPU | 17.55 µs | 672.0 ns | 17.55 µs | 7,467,328,275 |
| `ReplayRecordedCrop/2048` | CPU | 760.96 µs | 139.90 µs | 760.95 µs | 2,755,944,220 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Replay.ExecuteRecordedCropOnRealProviderAndRefuseChangedPins` | 231.56 µs | 10.71 µs |
| `Replay.RefuseRecordingFromAnotherSource` | 22.44 µs | 320.0 ns |

</details>

### report

[Benchmark](../../../apps/debugger/benches/report.cpp) · [Correctness tests](../../../apps/debugger/tests/report.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CheckLastPixelRegression/65536` | CPU | 7.83 µs | 708.4 ns | 7.83 µs | 8,372,140,491 |
| `CheckLastPixelRegression/1048576` | CPU | 60.65 µs | 2.77 µs | 60.64 µs | 17,290,185,547 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Report.RegressionRequiresCompatiblePinsAndCompleteEvidence` | 152.65 µs | 4.11 µs |
| `Report.FinalCaptureDoesNotProveIntermediateCauses` | 8.21 µs | 290.0 ns |

</details>

### session

[Benchmark](../../../apps/debugger/benches/session.cpp) · [Correctness tests](../../../apps/debugger/tests/session.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResolveTraceSources/4096` | CPU | 190.51 µs | 4.34 µs | 190.50 µs | 21,500,630 |
| `ResolveTraceSources/65536` | CPU | 4.896 ms | 167.63 µs | 4.896 ms | 13,384,664 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Session.ResolveQualifiedSourcesAndCheckCalibration` | 21.81 µs | 431.0 ns |
| `Session.IndependentOfPortOrderAndRejectAmbiguity` | 23.70 µs | 70.0 ns |

</details>

### spatial

[Benchmark](../../../apps/debugger/benches/spatial.cpp) · [Correctness tests](../../../apps/debugger/tests/spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RecoverVoxelMembers/4096` | CPU | 355.06 µs | 23.51 µs | 355.07 µs | 11,535,988 |
| `RecoverVoxelMembers/65536` | CPU | 19.313 ms | 540.25 µs | 19.396 ms | 3,393,366 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Spatial.RecoverSparseContributorsWithoutMatchingUnrelatedSensors` | 42.31 µs | 61.0 ns |
| `Spatial.DistinguishRecordedTrackLossFromUncapturedFace` | 24.25 µs | 120.0 ns |

</details>

### timeline

[Benchmark](../../../apps/debugger/benches/timeline.cpp) · [Correctness tests](../../../apps/debugger/tests/timeline.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResolveTraceRoute/256` | CPU | 8.37 µs | 360.4 ns | 8.37 µs | 30,600,296 |
| `ResolveTraceRoute/4096` | CPU | 257.41 µs | 11.11 µs | 257.40 µs | 15,912,414 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Timeline.SelectOnlyRequestedBranchAndKeepUnknownCounts` | 39.51 µs | 99.0 ns |
| `Timeline.RetainChannelFormatAndExposeCheckedNumericViews` | 35.14 µs | 51.0 ns |
| `Timeline.OversizedBroadcastDoesNotAllocateItsLogicalPayload` | 18.36 µs | 81.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)
