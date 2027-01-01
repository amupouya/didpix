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
| `PreviewQuarantine/4096` | cpu | 132.668 µs | 8.846 µs | 132.876 µs | 30,874,151.1 |
| `PreviewQuarantine/65536` | cpu | 3.322 ms | 399.527 µs | 3.322 ms | 19,727,461.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Change.PreviewAndCompensationPinRevisionsAndRetainDraft` | 86.583 µs | 1.252 µs |
| `Change.InvalidLastRowNoOpAndCancellation` | 52.940 µs | 952.000 ns |
| `Change.SharedDocumentMustAdvanceTogether` | 65.914 µs | 652.000 ns |
| `Change.ProtectedMemberCannotDisappearFromReplacementTables` | 64.011 µs | 150.000 ns |
| `Change.SchemaMigrationChecksEveryDocumentBeforePublication` | 54.824 µs | 141.000 ns |
| `Change.GroupMovesValidateFinalAssignmentsAndKeepFrozenMembers` | 156.184 µs | 229.000 ns |
| `Change.SparsePreviewOwnsBytesAndRejectsDuplicateKeys` | 3.586 ms | 65.343 µs |
| `Change.IdenticalPayloadStillRequiresCurrentDocumentHeads` | 35.006 µs | 231.000 ns |

</details>

<details>
<summary>diff.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/data/benches/diff.cpp) · [Tests](../../../modules/data/tests/diff.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CompareLocators/4096` | cpu | 239.634 µs | 42.655 µs | 239.590 µs | 17,092,699.6 |
| `CompareLocators/65536` | cpu | 4.315 ms | 724.304 µs | 4.315 ms | 15,186,310.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Diff.LocatorEncodingPixelsAndCalibrationAreIndependent` | 5.260 µs | 110.000 ns |
| `Diff.MergeContinuationAndPartialAbsence` | 29.486 µs | 10.000 ns |
| `Diff.AmbiguousExternalMappingsAreReported` | 18.735 µs | 50.000 ns |
| `Diff.GeometryEditDoesNotBecomeAClassChange` | 5.060 µs | 60.000 ns |

</details>

<details>
<summary>group.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/data/benches/group.cpp) · [Tests](../../../modules/data/tests/group.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `IndexVideoMembership/4096` | cpu | 974.396 µs | 30.704 µs | 974.380 µs | 4,203,631.8 |
| `IndexVideoMembership/65536` | cpu | 22.395 ms | 1.765 ms | 22.396 ms | 2,926,394.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Group.CandidateIsNotEquivalenceAndWitnessUsesRealEdges` | 51.999 µs | 171.000 ns |
| `Group.RejectsStaleAndContradictoryEvidence` | 21.981 µs | 4.178 µs |
| `Group.SkewedMembershipAvoidsPairs` | 173.216 ms | 1.062 ms |
| `Group.PermutedComponentsMatchIndependentFloodFill` | 838.041 µs | 8.996 µs |

</details>

<details>
<summary>lineage.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/data/benches/lineage.cpp) · [Tests](../../../modules/data/tests/lineage.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `TraceDerivedFrames/1024` | cpu | 160.265 µs | 5.175 µs | 160.256 µs | 6,389,409.8 |
| `TraceDerivedFrames/16384` | cpu | 4.838 ms | 345.807 µs | 4.838 ms | 3,386,594.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Lineage.DiamondPreservesSlotOrderAndOneRoot` | 34.966 µs | 792.000 ns |
| `Lineage.ExplicitBoundaryAndCycles` | 19.878 µs | 612.000 ns |
| `Lineage.IterativeLongHistory` | 57.298 ms | 53.009 µs |
| `Lineage.MosaicHoldsParentOrdinalsAndRecordedCorrespondences` | 57.409 µs | 581.000 ns |
| `Lineage.CropReplayKeepsTheSameDrawsAndExplicitEvidenceGaps` | 15.118 µs | 1.473 µs |

</details>

<details>
<summary>sample.cpp · 2 kernels · 7 scenarios</summary>

[Benchmark](../../../modules/data/benches/sample.cpp) · [Tests](../../../modules/data/tests/sample.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `InspectOrderedSamples/4096` | cpu | 103.880 µs | 2.863 µs | 103.948 µs | 39,430,168.5 |
| `InspectOrderedSamples/65536` | cpu | 4.371 ms | 416.900 µs | 4.374 ms | 14,992,459.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Sample.PreservesQualifiedAliasesSlotsAndEvidenceAfterInputExpires` | 37.581 µs | 1.953 µs |
| `Sample.BadMiddleRowsAndBoundedDiagnostics` | 46.447 µs | 2.896 µs |
| `Sample.BoundsAndCancellation` | 4.547 ms | 269.830 µs |
| `Sample.TypedColumnsRejectStaleScopeAndWrongTypes` | 14.037 µs | 431.000 ns |
| `Sample.StreamingInspectionAndDistinctFrames` | 16.802 µs | 1.182 µs |
| `Sample.MillionKeysFitBoundedStreamingInspection` | 230.650 ms | 4.738 ms |
| `Sample.SortedInspectionNeedsNoPermutationAndKeepsDuplicateOrdinal` | 18.034 µs | 461.000 ns |

</details>

<details>
<summary>select.cpp · 4 kernels · 10 scenarios</summary>

[Benchmark](../../../modules/data/benches/select.cpp) · [Tests](../../../modules/data/tests/select.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ComplementEvenSamples/4096` | cpu | 47.942 µs | 3.510 µs | 47.944 µs | 85,435,690.5 |
| `ComplementEvenSamples/65536` | cpu | 1.726 ms | 140.235 µs | 1.726 ms | 37,978,181.9 |
| `RankSampleScores/4096` | cpu | 425.019 µs | 43.433 µs | 424.998 µs | 9,637,226.7 |
| `RankSampleScores/65536` | cpu | 12.036 ms | 843.901 µs | 12.037 ms | 5,444,915.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Select.OrderedSetAlgebraAndRevisionResolution` | 30.227 µs | 330.000 ns |
| `Select.SameObjectAndUnknownUnderNegation` | 29.336 µs | 101.000 ns |
| `Select.CursorsPinQueryAndAdvanceOnNoMatches` | 22.422 µs | 50.000 ns |
| `Select.StableRankAndObjectFocus` | 15.099 µs | 71.000 ns |
| `Select.IndexedTextOwnsStringsAndCombinesSortedKeysInLeftOrder` | 25.438 µs | 241.000 ns |
| `Select.NeighborCorrectionDoesNotChangeTheSelectedObjectVersion` | 20.258 µs | 40.000 ns |
| `Select.ObjectCountsResetBetweenUnsortedEmptyAndIncompleteRows` | 22.874 µs | 89.000 ns |
| `Select.ReorderedProjectionsAndLabelsStayBoundToTheSameObject` | 55.946 µs | 1.273 µs |
| `Select.ComplementMergesShuffledReferencesAndRejectsStaleOrAbsentMembers` | 43.442 µs | 181.000 ns |
| `Select.ReorderedRankDoesNotRebuildTheSelectionAndResolutionKeepsRanks` | 26.750 µs | 300.000 ns |

</details>

<details>
<summary>snapshot.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/data/benches/snapshot.cpp) · [Tests](../../../modules/data/tests/snapshot.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `OrderSamples/64` | cpu | 5.225 µs | 74.018 ns | 5.224 µs | 12,249,904.3 |
| `OrderSamples/4096` | cpu | 478.854 µs | 32.383 µs | 478.859 µs | 8,553,751.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Snapshot.OrdersAndPinsBoundedPages` | 48.031 µs | 180.000 ns |
| `Snapshot.NoFalseAbsenceOrDuplicateAcrossBlocks` | 32.121 µs | 240.000 ns |
| `Snapshot.SparsePatchSharesUntouchedOwnersAndRejectsStaleCursor` | 3.976 ms | 162.267 µs |
| `Snapshot.SortedBatchesAreAdoptedWithoutPayloadCopies` | 20.659 µs | 1.493 µs |
| `Snapshot.MultiBlockMergeAgainstOrderedMap` | 1.003 ms | 3.676 µs |

</details>

<details>
<summary>split.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/data/benches/split.cpp) · [Tests](../../../modules/data/tests/split.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `AuditDisjointVideos/4096` | cpu | 1.809 ms | 205.968 µs | 1.809 ms | 2,263,653.8 |
| `AuditDisjointVideos/65536` | cpu | 62.652 ms | 2.817 ms | 62.677 ms | 1,046,034.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Split.ExhaustiveSmallAssignmentsAgainstIndependentRule` | 163.087 µs | 16.210 µs |
| `Split.DerivedCropCannotJoinOrEscapeClosedHoldout` | 49.033 µs | 2.354 µs |
| `Split.ChronologySupportAndOutputCaps` | 78.007 µs | 8.667 µs |
| `Split.NewSweepAndCropHaveIndependentLocksAndWitnesses` | 86.714 µs | 1.102 µs |
| `Split.WitnessLimitKeepsEarlierViolationsAndChecksLaterEvidence` | 17.623 µs | 50.000 ns |
| `Split.ChronologyUsesLatestEndAcrossAllEarlierPartitions` | 36.238 µs | 110.000 ns |

</details>

<details>
<summary>stats.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../modules/data/benches/stats.cpp) · [Tests](../../../modules/data/tests/stats.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `HistogramBatches/65536` | cpu | 1.011 ms | 108.777 µs | 1.011 ms | 64,832,981.9 |
| `HistogramBatches/1048576` | cpu | 16.268 ms | 566.035 µs | 16.268 ms | 64,454,751.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Stats.UnequalBatchesAndExplicitEdges` | 17.182 µs | 491.000 ns |
| `Stats.MultiLabelAndMultiView` | 22.372 µs | 10.000 ns |
| `Stats.OverflowLeavesAccumulatorIntact` | 25.749 µs | 70.000 ns |
| `Stats.MissingGroupAndBoundedExamples` | 14.076 µs | 61.000 ns |
| `Stats.RejectsStaleObjectFocusAndPreservesUnknownDenominators` | 26.991 µs | 401.000 ns |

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
