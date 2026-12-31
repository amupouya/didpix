# data · modules

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**9 file pairs · 20 kernel cases · 54 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>change.cpp · 2 kernels · 8 scenarios</summary>

[Benchmark](../../../modules/data/benches/change.cpp) · [Tests](../../../modules/data/tests/change.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PreviewQuarantine/4096` | cpu | 168.822 µs | 11.806 µs | 170.869 µs | 24,262,295.9 |
| `PreviewQuarantine/65536` | cpu | 3.089 ms | 190.722 µs | 3.089 ms | 21,216,166.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Change.PreviewAndCompensationPinRevisionsAndRetainDraft` | 155.924 µs | 16.481 µs |
| `Change.InvalidLastRowNoOpAndCancellation` | 92.635 µs | 7.875 µs |
| `Change.SharedDocumentMustAdvanceTogether` | 97.043 µs | 5.230 µs |
| `Change.ProtectedMemberCannotDisappearFromReplacementTables` | 87.425 µs | 5.090 µs |
| `Change.SchemaMigrationChecksEveryDocumentBeforePublication` | 81.133 µs | 7.144 µs |
| `Change.GroupMovesValidateFinalAssignmentsAndKeepFrozenMembers` | 259.320 µs | 30.818 µs |
| `Change.SparsePreviewOwnsBytesAndRejectsDuplicateKeys` | 6.477 ms | 370.780 µs |
| `Change.IdenticalPayloadStillRequiresCurrentDocumentHeads` | 71.735 µs | 1.623 µs |

</details>

<details>
<summary>diff.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/data/benches/diff.cpp) · [Tests](../../../modules/data/tests/diff.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CompareLocators/4096` | cpu | 242.649 µs | 28.374 µs | 242.940 µs | 16,880,329.6 |
| `CompareLocators/65536` | cpu | 4.002 ms | 106.145 µs | 4.002 ms | 16,374,288.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Diff.LocatorEncodingPixelsAndCalibrationAreIndependent` | 6.963 µs | 70.000 ns |
| `Diff.MergeContinuationAndPartialAbsence` | 39.304 µs | 250.000 ns |
| `Diff.AmbiguousExternalMappingsAreReported` | 24.766 µs | 100.000 ns |
| `Diff.GeometryEditDoesNotBecomeAClassChange` | 6.582 µs | 130.000 ns |

</details>

<details>
<summary>group.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/data/benches/group.cpp) · [Tests](../../../modules/data/tests/group.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `IndexVideoMembership/4096` | cpu | 854.086 µs | 6.256 µs | 854.001 µs | 4,795,768.3 |
| `IndexVideoMembership/65536` | cpu | 24.466 ms | 1.576 ms | 24.467 ms | 2,678,684.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Group.CandidateIsNotEquivalenceAndWitnessUsesRealEdges` | 56.546 µs | 1.332 µs |
| `Group.RejectsStaleAndContradictoryEvidence` | 26.099 µs | 261.000 ns |
| `Group.SkewedMembershipAvoidsPairs` | 207.774 ms | 1.028 ms |
| `Group.PermutedComponentsMatchIndependentFloodFill` | 892.094 µs | 10.220 µs |

</details>

<details>
<summary>lineage.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/data/benches/lineage.cpp) · [Tests](../../../modules/data/tests/lineage.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `TraceDerivedFrames/1024` | cpu | 210.031 µs | 9.391 µs | 210.149 µs | 4,875,476.3 |
| `TraceDerivedFrames/16384` | cpu | 5.324 ms | 278.550 µs | 5.324 ms | 3,077,559.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Lineage.DiamondPreservesSlotOrderAndOneRoot` | 33.984 µs | 771.000 ns |
| `Lineage.ExplicitBoundaryAndCycles` | 20.268 µs | 450.000 ns |
| `Lineage.IterativeLongHistory` | 62.816 ms | 412.568 µs |
| `Lineage.MosaicHoldsParentOrdinalsAndRecordedCorrespondences` | 50.997 µs | 522.000 ns |
| `Lineage.CropReplayKeepsTheSameDrawsAndExplicitEvidenceGaps` | 14.307 µs | 130.000 ns |

</details>

<details>
<summary>sample.cpp · 2 kernels · 7 scenarios</summary>

[Benchmark](../../../modules/data/benches/sample.cpp) · [Tests](../../../modules/data/tests/sample.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `InspectOrderedSamples/4096` | cpu | 122.816 µs | 5.406 µs | 122.803 µs | 33,350,676.3 |
| `InspectOrderedSamples/65536` | cpu | 3.384 ms | 53.827 µs | 3.384 ms | 19,366,591.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Sample.PreservesQualifiedAliasesSlotsAndEvidenceAfterInputExpires` | 41.789 µs | 5.019 µs |
| `Sample.BadMiddleRowsAndBoundedDiagnostics` | 51.707 µs | 4.528 µs |
| `Sample.BoundsAndCancellation` | 5.511 ms | 126.969 µs |
| `Sample.TypedColumnsRejectStaleScopeAndWrongTypes` | 20.468 µs | 2.344 µs |
| `Sample.StreamingInspectionAndDistinctFrames` | 21.811 µs | 2.264 µs |
| `Sample.MillionKeysFitBoundedStreamingInspection` | 289.315 ms | 6.495 ms |
| `Sample.SortedInspectionNeedsNoPermutationAndKeepsDuplicateOrdinal` | 18.124 µs | 350.000 ns |

</details>

<details>
<summary>select.cpp · 4 kernels · 10 scenarios</summary>

[Benchmark](../../../modules/data/benches/select.cpp) · [Tests](../../../modules/data/tests/select.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ComplementEvenSamples/4096` | cpu | 50.744 µs | 1.499 µs | 50.741 µs | 80,719,239.9 |
| `ComplementEvenSamples/65536` | cpu | 1.713 ms | 194.354 µs | 1.713 ms | 38,248,151.1 |
| `RankSampleScores/4096` | cpu | 492.461 µs | 22.247 µs | 492.510 µs | 8,317,402.5 |
| `RankSampleScores/65536` | cpu | 13.196 ms | 338.807 µs | 13.195 ms | 4,966,188.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Select.OrderedSetAlgebraAndRevisionResolution` | 48.662 µs | 831.000 ns |
| `Select.SameObjectAndUnknownUnderNegation` | 51.247 µs | 70.000 ns |
| `Select.CursorsPinQueryAndAdvanceOnNoMatches` | 33.773 µs | 10.000 ns |
| `Select.StableRankAndObjectFocus` | 24.095 µs | 301.000 ns |
| `Select.IndexedTextOwnsStringsAndCombinesSortedKeysInLeftOrder` | 42.870 µs | 922.000 ns |
| `Select.NeighborCorrectionDoesNotChangeTheSelectedObjectVersion` | 29.976 µs | 89.000 ns |
| `Select.ObjectCountsResetBetweenUnsortedEmptyAndIncompleteRows` | 35.187 µs | 151.000 ns |
| `Select.ReorderedProjectionsAndLabelsStayBoundToTheSameObject` | 89.709 µs | 1.032 µs |
| `Select.ComplementMergesShuffledReferencesAndRejectsStaleOrAbsentMembers` | 65.193 µs | 240.000 ns |
| `Select.ReorderedRankDoesNotRebuildTheSelectionAndResolutionKeepsRanks` | 40.787 µs | 70.000 ns |

</details>

<details>
<summary>snapshot.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/data/benches/snapshot.cpp) · [Tests](../../../modules/data/tests/snapshot.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `OrderSamples/64` | cpu | 6.011 µs | 56.863 ns | 6.011 µs | 10,646,454.8 |
| `OrderSamples/4096` | cpu | 566.723 µs | 57.645 µs | 567.157 µs | 7,227,520.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Snapshot.OrdersAndPinsBoundedPages` | 98.817 µs | 3.716 µs |
| `Snapshot.NoFalseAbsenceOrDuplicateAcrossBlocks` | 49.042 µs | 1.162 µs |
| `Snapshot.SparsePatchSharesUntouchedOwnersAndRejectsStaleCursor` | 5.384 ms | 1.002 ms |
| `Snapshot.SortedBatchesAreAdoptedWithoutPayloadCopies` | 36.058 µs | 632.000 ns |
| `Snapshot.MultiBlockMergeAgainstOrderedMap` | 1.326 ms | 124.615 µs |

</details>

<details>
<summary>split.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/data/benches/split.cpp) · [Tests](../../../modules/data/tests/split.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `AuditDisjointVideos/4096` | cpu | 2.427 ms | 147.831 µs | 2.430 ms | 1,687,398.0 |
| `AuditDisjointVideos/65536` | cpu | 74.184 ms | 9.862 ms | 74.457 ms | 883,428.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Split.ExhaustiveSmallAssignmentsAgainstIndependentRule` | 296.610 µs | 952.000 ns |
| `Split.DerivedCropCannotJoinOrEscapeClosedHoldout` | 92.294 µs | 5.280 µs |
| `Split.ChronologySupportAndOutputCaps` | 138.932 µs | 20.000 ns |
| `Split.NewSweepAndCropHaveIndependentLocksAndWitnesses` | 163.599 µs | 1.543 µs |
| `Split.WitnessLimitKeepsEarlierViolationsAndChecksLaterEvidence` | 35.246 µs | 932.000 ns |
| `Split.ChronologyUsesLatestEndAcrossAllEarlierPartitions` | 66.566 µs | 5.130 µs |

</details>

<details>
<summary>stats.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/data/benches/stats.cpp) · [Tests](../../../modules/data/tests/stats.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `HistogramBatches/65536` | cpu | 1.788 ms | 411.539 µs | 1.790 ms | 36,651,880.7 |
| `HistogramBatches/1048576` | cpu | 22.526 ms | 2.452 ms | 22.526 ms | 46,549,506.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Stats.UnequalBatchesAndExplicitEdges` | 23.625 µs | 1.022 µs |
| `Stats.MultiLabelAndMultiView` | 33.053 µs | 2.565 µs |
| `Stats.OverflowLeavesAccumulatorIntact` | 34.905 µs | 410.000 ns |
| `Stats.MissingGroupAndBoundedExamples` | 19.497 µs | 451.000 ns |
| `Stats.RejectsStaleObjectFocusAndPreservesUnknownDenominators` | 36.770 µs | 291.000 ns |

</details>

## Earlier measurements
<!-- current:end -->

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/datasets.md) · [Component](../../../modules/data)

**9 file pairs · 20 Release cases · 54 Debug scenarios**

Dataset membership, selection, grouping and version comparisons. The cases distinguish ordered subjects from shuffled input.

## Measurements

[change](#change) · [diff](#diff) · [group](#group) · [lineage](#lineage) · [sample](#sample) · [select](#select) · [snapshot](#snapshot) · [split](#split) · [stats](#stats)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### change

[Benchmark](../../../modules/data/benches/change.cpp) · [Correctness tests](../../../modules/data/tests/change.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PreviewQuarantine/4096` | CPU | 158.25 µs | 13.32 µs | 158.45 µs | 25,883,407 |
| `PreviewQuarantine/65536` | CPU | 2.954 ms | 256.82 µs | 2.954 ms | 22,187,190 |

<details>
<summary>Debug scenarios (8)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Change.PreviewAndCompensationPinRevisionsAndRetainDraft` | 95.41 µs | 1.62 µs |
| `Change.InvalidLastRowNoOpAndCancellation` | 57.49 µs | 39.0 ns |
| `Change.SharedDocumentMustAdvanceTogether` | 71.16 µs | 731.0 ns |
| `Change.ProtectedMemberCannotDisappearFromReplacementTables` | 71.80 µs | 832.0 ns |
| `Change.SchemaMigrationChecksEveryDocumentBeforePublication` | 64.33 µs | 4.69 µs |
| `Change.GroupMovesValidateFinalAssignmentsAndKeepFrozenMembers` | 171.90 µs | 2.99 µs |
| `Change.SparsePreviewOwnsBytesAndRejectsDuplicateKeys` | 4.317 ms | 23.95 µs |
| `Change.IdenticalPayloadStillRequiresCurrentDocumentHeads` | 37.23 µs | 111.0 ns |

</details>

### diff

[Benchmark](../../../modules/data/benches/diff.cpp) · [Correctness tests](../../../modules/data/tests/diff.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CompareLocators/4096` | CPU | 227.68 µs | 2.32 µs | 227.65 µs | 17,990,223 |
| `CompareLocators/65536` | CPU | 3.656 ms | 124.78 µs | 3.656 ms | 17,925,870 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Diff.LocatorEncodingPixelsAndCalibrationAreIndependent` | 5.82 µs | 61.0 ns |
| `Diff.MergeContinuationAndPartialAbsence` | 33.18 µs | 440.0 ns |
| `Diff.AmbiguousExternalMappingsAreReported` | 21.25 µs | 541.0 ns |
| `Diff.GeometryEditDoesNotBecomeAClassChange` | 5.59 µs | 100.0 ns |

</details>

### group

[Benchmark](../../../modules/data/benches/group.cpp) · [Correctness tests](../../../modules/data/tests/group.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `IndexVideoMembership/4096` | CPU | 858.26 µs | 73.96 µs | 858.22 µs | 4,772,438 |
| `IndexVideoMembership/65536` | CPU | 22.937 ms | 1.753 ms | 22.937 ms | 2,857,224 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Group.CandidateIsNotEquivalenceAndWitnessUsesRealEdges` | 61.01 µs | 1.12 µs |
| `Group.RejectsStaleAndContradictoryEvidence` | 17.44 µs | 1.75 µs |
| `Group.SkewedMembershipAvoidsPairs` | 213.327 ms | 962.79 µs |
| `Group.PermutedComponentsMatchIndependentFloodFill` | 1.116 ms | 26.86 µs |

</details>

### lineage

[Benchmark](../../../modules/data/benches/lineage.cpp) · [Correctness tests](../../../modules/data/tests/lineage.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `TraceDerivedFrames/1024` | CPU | 200.65 µs | 19.39 µs | 200.65 µs | 5,103,351 |
| `TraceDerivedFrames/16384` | CPU | 5.013 ms | 668.26 µs | 5.013 ms | 3,268,265 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Lineage.DiamondPreservesSlotOrderAndOneRoot` | 33.70 µs | 401.0 ns |
| `Lineage.ExplicitBoundaryAndCycles` | 19.97 µs | 90.0 ns |
| `Lineage.IterativeLongHistory` | 63.581 ms | 859.87 µs |
| `Lineage.MosaicHoldsParentOrdinalsAndRecordedCorrespondences` | 49.51 µs | 2.91 µs |
| `Lineage.CropReplayKeepsTheSameDrawsAndExplicitEvidenceGaps` | 14.71 µs | 281.0 ns |

</details>

### sample

[Benchmark](../../../modules/data/benches/sample.cpp) · [Correctness tests](../../../modules/data/tests/sample.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `InspectOrderedSamples/4096` | CPU | 114.77 µs | 9.45 µs | 114.75 µs | 35,687,678 |
| `InspectOrderedSamples/65536` | CPU | 4.566 ms | 1.315 ms | 4.566 ms | 14,352,103 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Sample.PreservesQualifiedAliasesSlotsAndEvidenceAfterInputExpires` | 43.82 µs | 2.23 µs |
| `Sample.BadMiddleRowsAndBoundedDiagnostics` | 49.85 µs | 1.69 µs |
| `Sample.BoundsAndCancellation` | 4.707 ms | 719.37 µs |
| `Sample.TypedColumnsRejectStaleScopeAndWrongTypes` | 16.15 µs | 1.74 µs |
| `Sample.StreamingInspectionAndDistinctFrames` | 16.42 µs | 1.83 µs |
| `Sample.MillionKeysFitBoundedStreamingInspection` | 241.553 ms | 487.42 µs |
| `Sample.SortedInspectionNeedsNoPermutationAndKeepsDuplicateOrdinal` | 18.30 µs | 461.0 ns |

</details>

### select

[Benchmark](../../../modules/data/benches/select.cpp) · [Correctness tests](../../../modules/data/tests/select.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ComplementEvenSamples/4096` | CPU | 48.56 µs | 4.52 µs | 48.56 µs | 84,346,243 |
| `ComplementEvenSamples/65536` | CPU | 2.026 ms | 201.27 µs | 2.028 ms | 32,347,293 |
| `RankSampleScores/4096` | CPU | 449.40 µs | 33.19 µs | 449.34 µs | 9,114,389 |
| `RankSampleScores/65536` | CPU | 12.594 ms | 1.507 ms | 12.670 ms | 5,203,819 |

<details>
<summary>Debug scenarios (10)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Select.OrderedSetAlgebraAndRevisionResolution` | 33.21 µs | 271.0 ns |
| `Select.SameObjectAndUnknownUnderNegation` | 30.48 µs | 241.0 ns |
| `Select.CursorsPinQueryAndAdvanceOnNoMatches` | 23.48 µs | 372.0 ns |
| `Select.StableRankAndObjectFocus` | 14.99 µs | 1.0 ns |
| `Select.IndexedTextOwnsStringsAndCombinesSortedKeysInLeftOrder` | 25.71 µs | 291.0 ns |
| `Select.NeighborCorrectionDoesNotChangeTheSelectedObjectVersion` | 20.18 µs | 130.0 ns |
| `Select.ObjectCountsResetBetweenUnsortedEmptyAndIncompleteRows` | 22.83 µs | 90.0 ns |
| `Select.ReorderedProjectionsAndLabelsStayBoundToTheSameObject` | 55.84 µs | 1.22 µs |
| `Select.ComplementMergesShuffledReferencesAndRejectsStaleOrAbsentMembers` | 43.45 µs | 321.0 ns |
| `Select.ReorderedRankDoesNotRebuildTheSelectionAndResolutionKeepsRanks` | 37.04 µs | 8.58 µs |

</details>

### snapshot

[Benchmark](../../../modules/data/benches/snapshot.cpp) · [Correctness tests](../../../modules/data/tests/snapshot.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `OrderSamples/64` | CPU | 6.00 µs | 437.4 ns | 6.00 µs | 10,658,193 |
| `OrderSamples/4096` | CPU | 574.50 µs | 65.83 µs | 578.12 µs | 7,129,623 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Snapshot.OrdersAndPinsBoundedPages` | 57.33 µs | 2.10 µs |
| `Snapshot.NoFalseAbsenceOrDuplicateAcrossBlocks` | 36.50 µs | 261.0 ns |
| `Snapshot.SparsePatchSharesUntouchedOwnersAndRejectsStaleCursor` | 4.189 ms | 86.10 µs |
| `Snapshot.SortedBatchesAreAdoptedWithoutPayloadCopies` | 25.23 µs | 2.57 µs |
| `Snapshot.MultiBlockMergeAgainstOrderedMap` | 1.257 ms | 41.56 µs |

</details>

### split

[Benchmark](../../../modules/data/benches/split.cpp) · [Correctness tests](../../../modules/data/tests/split.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `AuditDisjointVideos/4096` | CPU | 2.241 ms | 262.21 µs | 2.413 ms | 1,828,097 |
| `AuditDisjointVideos/65536` | CPU | 61.923 ms | 10.388 ms | 63.752 ms | 1,058,345 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Split.ExhaustiveSmallAssignmentsAgainstIndependentRule` | 167.82 µs | 3.86 µs |
| `Split.DerivedCropCannotJoinOrEscapeClosedHoldout` | 51.06 µs | 1.58 µs |
| `Split.ChronologySupportAndOutputCaps` | 75.74 µs | 2.88 µs |
| `Split.NewSweepAndCropHaveIndependentLocksAndWitnesses` | 111.92 µs | 211.0 ns |
| `Split.WitnessLimitKeepsEarlierViolationsAndChecksLaterEvidence` | 19.30 µs | 109.0 ns |
| `Split.ChronologyUsesLatestEndAcrossAllEarlierPartitions` | 41.39 µs | 140.0 ns |

</details>

### stats

[Benchmark](../../../modules/data/benches/stats.cpp) · [Correctness tests](../../../modules/data/tests/stats.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `HistogramBatches/65536` | CPU | 1.137 ms | 204.86 µs | 1.137 ms | 57,632,647 |
| `HistogramBatches/1048576` | CPU | 22.081 ms | 4.333 ms | 22.081 ms | 47,487,894 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Stats.UnequalBatchesAndExplicitEdges` | 18.64 µs | 40.0 ns |
| `Stats.MultiLabelAndMultiView` | 24.81 µs | 341.0 ns |
| `Stats.OverflowLeavesAccumulatorIntact` | 31.03 µs | 1.0 ns |
| `Stats.MissingGroupAndBoundedExamples` | 15.87 µs | 341.0 ns |
| `Stats.RejectsStaleObjectFocusAndPreservesUnknownDenominators` | 29.09 µs | 400.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)
