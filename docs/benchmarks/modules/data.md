# data · modules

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
