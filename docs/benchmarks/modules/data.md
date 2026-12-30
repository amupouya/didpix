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
| `PreviewQuarantine/4096` | CPU | 190.51 µs | 5.64 µs | 190.54 µs | 21,500,210 |
| `PreviewQuarantine/65536` | CPU | 3.921 ms | 231.98 µs | 3.920 ms | 16,713,969 |

<details>
<summary>Debug scenarios (8)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Change.PreviewAndCompensationPinRevisionsAndRetainDraft` | 110.44 µs | 21.0 ns |
| `Change.InvalidLastRowNoOpAndCancellation` | 66.33 µs | 671.0 ns |
| `Change.SharedDocumentMustAdvanceTogether` | 82.62 µs | 0.0 ns |
| `Change.ProtectedMemberCannotDisappearFromReplacementTables` | 78.96 µs | 0.0 ns |
| `Change.SchemaMigrationChecksEveryDocumentBeforePublication` | 70.33 µs | 872.0 ns |
| `Change.GroupMovesValidateFinalAssignmentsAndKeepFrozenMembers` | 195.07 µs | 20.0 ns |
| `Change.SparsePreviewOwnsBytesAndRejectsDuplicateKeys` | 4.727 ms | 6.39 µs |
| `Change.IdenticalPayloadStillRequiresCurrentDocumentHeads` | 39.17 µs | 791.0 ns |

</details>

### diff

[Benchmark](../../../modules/data/benches/diff.cpp) · [Correctness tests](../../../modules/data/tests/diff.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CompareLocators/4096` | CPU | 329.80 µs | 11.34 µs | 329.80 µs | 12,419,798 |
| `CompareLocators/65536` | CPU | 5.524 ms | 130.79 µs | 5.524 ms | 11,863,303 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Diff.LocatorEncodingPixelsAndCalibrationAreIndependent` | 6.86 µs | 20.0 ns |
| `Diff.MergeContinuationAndPartialAbsence` | 39.00 µs | 60.0 ns |
| `Diff.AmbiguousExternalMappingsAreReported` | 25.17 µs | 982.0 ns |
| `Diff.GeometryEditDoesNotBecomeAClassChange` | 6.58 µs | 40.0 ns |

</details>

### group

[Benchmark](../../../modules/data/benches/group.cpp) · [Correctness tests](../../../modules/data/tests/group.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `IndexVideoMembership/4096` | CPU | 1.152 ms | 22.13 µs | 1.152 ms | 3,556,282 |
| `IndexVideoMembership/65536` | CPU | 28.383 ms | 752.05 µs | 28.383 ms | 2,309,006 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Group.CandidateIsNotEquivalenceAndWitnessUsesRealEdges` | 71.53 µs | 2.30 µs |
| `Group.RejectsStaleAndContradictoryEvidence` | 29.83 µs | 9.54 µs |
| `Group.SkewedMembershipAvoidsPairs` | 250.702 ms | 731.26 µs |
| `Group.PermutedComponentsMatchIndependentFloodFill` | 1.251 ms | 13.29 µs |

</details>

### lineage

[Benchmark](../../../modules/data/benches/lineage.cpp) · [Correctness tests](../../../modules/data/tests/lineage.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `TraceDerivedFrames/1024` | CPU | 267.53 µs | 12.51 µs | 267.54 µs | 3,827,627 |
| `TraceDerivedFrames/16384` | CPU | 7.200 ms | 314.78 µs | 7.199 ms | 2,275,669 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Lineage.DiamondPreservesSlotOrderAndOneRoot` | 50.83 µs | 320.0 ns |
| `Lineage.ExplicitBoundaryAndCycles` | 32.47 µs | 60.0 ns |
| `Lineage.IterativeLongHistory` | 86.357 ms | 3.723 ms |
| `Lineage.MosaicHoldsParentOrdinalsAndRecordedCorrespondences` | 63.71 µs | 3.71 µs |
| `Lineage.CropReplayKeepsTheSameDrawsAndExplicitEvidenceGaps` | 21.66 µs | 571.0 ns |

</details>

### sample

[Benchmark](../../../modules/data/benches/sample.cpp) · [Correctness tests](../../../modules/data/tests/sample.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `InspectOrderedSamples/4096` | CPU | 138.12 µs | 6.47 µs | 138.10 µs | 29,655,479 |
| `InspectOrderedSamples/65536` | CPU | 4.649 ms | 521.48 µs | 4.649 ms | 14,096,733 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Sample.PreservesQualifiedAliasesSlotsAndEvidenceAfterInputExpires` | 44.56 µs | 1.72 µs |
| `Sample.BadMiddleRowsAndBoundedDiagnostics` | 52.95 µs | 3.22 µs |
| `Sample.BoundsAndCancellation` | 5.315 ms | 234.63 µs |
| `Sample.TypedColumnsRejectStaleScopeAndWrongTypes` | 18.91 µs | 2.20 µs |
| `Sample.StreamingInspectionAndDistinctFrames` | 18.82 µs | 351.0 ns |
| `Sample.MillionKeysFitBoundedStreamingInspection` | 286.914 ms | 3.572 ms |
| `Sample.SortedInspectionNeedsNoPermutationAndKeepsDuplicateOrdinal` | 20.48 µs | 40.0 ns |

</details>

### select

[Benchmark](../../../modules/data/benches/select.cpp) · [Correctness tests](../../../modules/data/tests/select.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ComplementEvenSamples/4096` | CPU | 61.38 µs | 4.39 µs | 61.36 µs | 66,735,237 |
| `ComplementEvenSamples/65536` | CPU | 2.531 ms | 120.36 µs | 2.534 ms | 25,893,650 |
| `RankSampleScores/4096` | CPU | 635.79 µs | 38.16 µs | 635.80 µs | 6,442,362 |
| `RankSampleScores/65536` | CPU | 15.264 ms | 362.99 µs | 15.263 ms | 4,293,432 |

<details>
<summary>Debug scenarios (10)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Select.OrderedSetAlgebraAndRevisionResolution` | 38.19 µs | 60.0 ns |
| `Select.SameObjectAndUnknownUnderNegation` | 39.67 µs | 280.0 ns |
| `Select.CursorsPinQueryAndAdvanceOnNoMatches` | 27.58 µs | 231.0 ns |
| `Select.StableRankAndObjectFocus` | 19.16 µs | 0.0 ns |
| `Select.IndexedTextOwnsStringsAndCombinesSortedKeysInLeftOrder` | 32.99 µs | 29.0 ns |
| `Select.NeighborCorrectionDoesNotChangeTheSelectedObjectVersion` | 24.39 µs | 121.0 ns |
| `Select.ObjectCountsResetBetweenUnsortedEmptyAndIncompleteRows` | 28.04 µs | 70.0 ns |
| `Select.ReorderedProjectionsAndLabelsStayBoundToTheSameObject` | 72.87 µs | 61.0 ns |
| `Select.ComplementMergesShuffledReferencesAndRejectsStaleOrAbsentMembers` | 55.38 µs | 111.0 ns |
| `Select.ReorderedRankDoesNotRebuildTheSelectionAndResolutionKeepsRanks` | 33.41 µs | 250.0 ns |

</details>

### snapshot

[Benchmark](../../../modules/data/benches/snapshot.cpp) · [Correctness tests](../../../modules/data/tests/snapshot.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `OrderSamples/64` | CPU | 7.21 µs | 301.8 ns | 7.20 µs | 8,880,775 |
| `OrderSamples/4096` | CPU | 680.16 µs | 58.07 µs | 680.13 µs | 6,022,088 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Snapshot.OrdersAndPinsBoundedPages` | 58.40 µs | 280.0 ns |
| `Snapshot.NoFalseAbsenceOrDuplicateAcrossBlocks` | 41.10 µs | 270.0 ns |
| `Snapshot.SparsePatchSharesUntouchedOwnersAndRejectsStaleCursor` | 4.776 ms | 233.42 µs |
| `Snapshot.SortedBatchesAreAdoptedWithoutPayloadCopies` | 26.60 µs | 2.02 µs |
| `Snapshot.MultiBlockMergeAgainstOrderedMap` | 1.273 ms | 4.53 µs |

</details>

### split

[Benchmark](../../../modules/data/benches/split.cpp) · [Correctness tests](../../../modules/data/tests/split.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `AuditDisjointVideos/4096` | CPU | 2.541 ms | 79.18 µs | 2.540 ms | 1,612,278 |
| `AuditDisjointVideos/65536` | CPU | 83.461 ms | 1.493 ms | 83.501 ms | 785,230 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Split.ExhaustiveSmallAssignmentsAgainstIndependentRule` | 196.38 µs | 2.26 µs |
| `Split.DerivedCropCannotJoinOrEscapeClosedHoldout` | 58.40 µs | 311.0 ns |
| `Split.ChronologySupportAndOutputCaps` | 84.00 µs | 891.0 ns |
| `Split.NewSweepAndCropHaveIndependentLocksAndWitnesses` | 111.37 µs | 320.0 ns |
| `Split.WitnessLimitKeepsEarlierViolationsAndChecksLaterEvidence` | 22.57 µs | 161.0 ns |
| `Split.ChronologyUsesLatestEndAcrossAllEarlierPartitions` | 47.91 µs | 1.09 µs |

</details>

### stats

[Benchmark](../../../modules/data/benches/stats.cpp) · [Correctness tests](../../../modules/data/tests/stats.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `HistogramBatches/65536` | CPU | 1.613 ms | 16.42 µs | 1.612 ms | 40,632,016 |
| `HistogramBatches/1048576` | CPU | 26.058 ms | 663.29 µs | 26.058 ms | 40,240,776 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Stats.UnequalBatchesAndExplicitEdges` | 22.70 µs | 270.0 ns |
| `Stats.MultiLabelAndMultiView` | 28.51 µs | 80.0 ns |
| `Stats.OverflowLeavesAccumulatorIntact` | 36.90 µs | 161.0 ns |
| `Stats.MissingGroupAndBoundedExamples` | 18.08 µs | 30.0 ns |
| `Stats.RejectsStaleObjectFocusAndPreservesUnknownDenominators` | 35.05 µs | 40.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)
