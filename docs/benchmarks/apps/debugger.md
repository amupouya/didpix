# debugger · workflows

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**12 file pairs · 27 kernel cases · 33 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>branch.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/debugger/benches/branch.cpp) · [Tests](../../../apps/debugger/tests/branch.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `FindDivergingBranch/65536` | cpu | 6.520 µs | 347.112 ns | 6.523 µs | 10,052,196,512.1 |
| `FindDivergingBranch/1048576` | cpu | 66.049 µs | 800.940 ns | 66.045 µs | 15,875,785,619.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Branch.KeepBothFirstDifferencesAndSuppressDownstreamMerge` | 221.357 µs | 5.942 µs |
| `Branch.MissingRootIsNotAnUnchangedCheckpoint` | 191.501 µs | 1.302 µs |
| `Branch.CompareSiblingRootsWithoutCountingUnrelatedPorts` | 69.601 µs | 892.000 ns |

</details>

<details>
<summary>capture.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/debugger/benches/capture.cpp) · [Tests](../../../apps/debugger/tests/capture.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CapturePaddedPixels/512` | cpu | 24.722 µs | 263.728 ns | 24.720 µs | 10,603,666,783.9 |
| `CapturePaddedPixels/2048` | cpu | 1.106 ms | 95.372 µs | 1.106 ms | 3,793,024,054.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Capture.GatherStridedPixelsAndEvictWithoutErasingDecisions` | 43.092 µs | 430.000 ns |
| `Capture.CheckpointSelectionAndBroadcastBudgetPrecedeGather` | 47.089 µs | 1.944 µs |
| `Capture.CountDistinctObjectsAndDiscardRedactedGeometry` | 41.107 µs | 1.584 µs |

</details>

<details>
<summary>case.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/debugger/benches/case.cpp) · [Tests](../../../apps/debugger/tests/case.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `IsolateFirstHalf/256` | cpu | 194.254 µs | 18.589 µs | 194.244 µs | 1,317,859.7 |
| `IsolateFirstHalf/4096` | cpu | 3.182 ms | 197.456 µs | 3.182 ms | 1,287,108.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Case.IntermediateOutputEliminatesSiblingAndDownstreamWork` | 211.709 µs | 2.976 µs |
| `Case.KeepAncestorsAndRejectMissingPort` | 291.340 µs | 17.523 µs |

</details>

<details>
<summary>coords.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/debugger/benches/coords.cpp) · [Tests](../../../apps/debugger/tests/coords.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ComposeCropPath/256` | cpu | 9.330 µs | 127.367 ns | 9.329 µs | 27,438,221.8 |
| `ComposeCropPath/4096` | cpu | 212.877 µs | 10.797 µs | 212.873 µs | 19,241,124.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Coords.CroppedPixelsAreNeverReconstructed` | 52.469 µs | 3.316 µs |
| `Coords.InvertMirrorAndRejectDisconnectedPaths` | 41.849 µs | 3.597 µs |

</details>

<details>
<summary>diff.cpp · 5 kernels · 6 scenarios</summary>

[Benchmark](../../../apps/debugger/benches/diff.cpp) · [Tests](../../../apps/debugger/tests/diff.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DiffTrace/1024` | cpu | 3.504 µs | 90.313 ns | 3.504 µs | 292,229,117.6 |
| `DiffTrace/65536` | cpu | 5.665 µs | 340.543 ns | 5.722 µs | 11,569,178,908.5 |
| `DiffTrace/4194304` | cpu | 496.977 µs | 18.586 µs | 497.798 µs | 8,439,631,116.1 |
| `DiffTraceEarly/65536` | cpu | 603.872 µs | 5.116 µs | 603.834 µs | 108,526,303.8 |
| `DiffTraceEarly/4194304` | cpu | 31.240 ms | 526.910 µs | 31.256 ms | 134,259,221.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Diff.ToleranceAndFirstLogicalMismatch` | 53.931 µs | 1.193 µs |
| `Diff.SameObjectCountDifferentGeometryAndRedaction` | 47.841 µs | 180.000 ns |
| `Diff.MissingPayloadMetadataDoesNotProveAChange` | 28.003 µs | 962.000 ns |
| `Diff.MissingDecisionDoesNotProveObjectLoss` | 34.596 µs | 1.353 µs |
| `Diff.UnknownDecisionIsNotAConfirmedMismatch` | 53.131 µs | 722.000 ns |
| `Diff.EqualOutputSizesDoNotHideDifferentSourceCrops` | 35.898 µs | 752.000 ns |

</details>

<details>
<summary>filter.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/debugger/benches/filter.cpp) · [Tests](../../../apps/debugger/tests/filter.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ClassifyVisibilityDrops/4096` | cpu | 157.700 µs | 7.061 µs | 157.694 µs | 25,973,449.5 |
| `ClassifyVisibilityDrops/65536` | cpu | 2.500 ms | 55.711 µs | 2.500 ms | 26,214,609.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Filter.DistinguishIntentionalDropFromUnexpectedDropAtInclusiveThreshold` | 35.717 µs | 1.373 µs |
| `Filter.ReevaluateOneCropUnderTwoRules` | 40.316 µs | 1.002 µs |

</details>

<details>
<summary>object.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/debugger/benches/object.cpp) · [Tests](../../../apps/debugger/tests/object.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `TraceObjectChanges/256` | cpu | 18.841 µs | 1.148 µs | 18.838 µs | 13,587,287.3 |
| `TraceObjectChanges/4096` | cpu | 441.601 µs | 57.762 µs | 441.572 µs | 9,275,348.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Object.FirstChangeOnEachBranchAndSeparateFirstDrop` | 62.639 µs | 3.637 µs |
| `Object.MissingPredecessorCannotEstablishCause` | 28.403 µs | 2.074 µs |
| `Object.OrphanedFinalRecordIsNotAProvenFirstCause` | 17.853 µs | 971.000 ns |
| `Object.SourceOnAnotherInputDoesNotEstablishCause` | 18.915 µs | 1.492 µs |

</details>

<details>
<summary>replay.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/debugger/benches/replay.cpp) · [Tests](../../../apps/debugger/tests/replay.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReplayRecordedCrop/512` | cpu | 16.029 µs | 3.144 µs | 16.028 µs | 8,176,953,936.7 |
| `ReplayRecordedCrop/2048` | cpu | 1.073 ms | 191.284 µs | 1.073 ms | 1,954,471,940.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Replay.ExecuteRecordedCropOnRealProviderAndRefuseChangedPins` | 233.912 µs | 1.713 µs |
| `Replay.RefuseRecordingFromAnotherSource` | 25.268 µs | 471.000 ns |

</details>

<details>
<summary>report.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/debugger/benches/report.cpp) · [Tests](../../../apps/debugger/tests/report.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CheckLastPixelRegression/65536` | cpu | 5.705 µs | 319.605 ns | 5.705 µs | 11,486,737,163.9 |
| `CheckLastPixelRegression/1048576` | cpu | 60.422 µs | 4.388 µs | 60.419 µs | 17,354,277,733.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Report.RegressionRequiresCompatiblePinsAndCompleteEvidence` | 151.216 µs | 7.064 µs |
| `Report.FinalCaptureDoesNotProveIntermediateCauses` | 8.446 µs | 470.000 ns |

</details>

<details>
<summary>session.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/debugger/benches/session.cpp) · [Tests](../../../apps/debugger/tests/session.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ResolveTraceSources/4096` | cpu | 181.872 µs | 16.719 µs | 181.864 µs | 22,521,344.1 |
| `ResolveTraceSources/65536` | cpu | 4.066 ms | 336.859 µs | 4.066 ms | 16,118,266.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Session.ResolveQualifiedSourcesAndCheckCalibration` | 22.913 µs | 2.665 µs |
| `Session.IndependentOfPortOrderAndRejectAmbiguity` | 23.635 µs | 1.583 µs |

</details>

<details>
<summary>spatial.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/debugger/benches/spatial.cpp) · [Tests](../../../apps/debugger/tests/spatial.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RecoverVoxelMembers/4096` | cpu | 274.603 µs | 46.879 µs | 274.562 µs | 14,916,100.8 |
| `RecoverVoxelMembers/65536` | cpu | 17.381 ms | 44.384 µs | 17.382 ms | 3,770,504.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Spatial.RecoverSparseContributorsWithoutMatchingUnrelatedSensors` | 40.266 µs | 1.373 µs |
| `Spatial.DistinguishRecordedTrackLossFromUncapturedFace` | 19.817 µs | 170.000 ns |

</details>

<details>
<summary>timeline.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/debugger/benches/timeline.cpp) · [Tests](../../../apps/debugger/tests/timeline.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ResolveTraceRoute/256` | cpu | 6.731 µs | 152.536 ns | 6.730 µs | 38,032,979.2 |
| `ResolveTraceRoute/4096` | cpu | 229.806 µs | 7.357 µs | 229.810 µs | 17,823,765.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Timeline.SelectOnlyRequestedBranchAndKeepUnknownCounts` | 57.318 µs | 822.000 ns |
| `Timeline.RetainChannelFormatAndExposeCheckedNumericViews` | 34.335 µs | 2.866 µs |
| `Timeline.OversizedBroadcastDoesNotAllocateItsLogicalPayload` | 17.403 µs | 381.000 ns |

</details>

## Earlier measurements
<!-- current:end -->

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
