# ann · modules

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/datasets.md) · [Component](../../../modules/ann)

**13 file pairs · 26 Release cases · 52 Debug scenarios**

Annotation schemas, shapes, policies, identities and edits. The cases operate on annotation records in memory.

## Measurements

[attr](#attr) · [coverage](#coverage) · [edit](#edit) · [object](#object) · [policy](#policy) · [proposal](#proposal) · [review](#review) · [revision](#revision) · [schema](#schema) · [schema_preview](#schema_preview) · [shape](#shape) · [track](#track) · [visibility](#visibility)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### attr

[Benchmark](../../../modules/ann/benches/attr.cpp) · [Correctness tests](../../../modules/ann/tests/attr.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `FindAttributeFields/4096` | CPU | 192.40 µs | 5.25 µs | 192.40 µs | 21,288,460 |
| `FindAttributeFields/65536` | CPU | 5.766 ms | 305.95 µs | 5.766 ms | 11,366,715 |

<details>
<summary>Debug scenarios (9)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Attributes.OwnsDefinitionsAndSortsExactKeys` | 41.51 µs | 412.0 ns |
| `Attributes.RejectsInvalidDefinitionsBeforeUse` | 197.80 µs | 2.24 µs |
| `Attributes.PreservesExactValuesAndReportsOnlyInvalidMiddleRow` | 50.67 µs | 2.20 µs |
| `Attributes.PresenceIsIndependentOfLengthAndValue` | 12.47 µs | 442.0 ns |
| `Attributes.OrderedRowsAcceptBoundariesWithoutNumericCoercion` | 47.21 µs | 2.45 µs |
| `Attributes.ChoicesAndNumericAllowedSets` | 44.75 µs | 651.0 ns |
| `Attributes.DiagnosticLimitNeverConvertsAnErrorIntoSuccess` | 12.00 µs | 220.0 ns |
| `Attributes.InputLimitsIncludeUnknownAndDuplicateValues` | 44.62 µs | 4.96 µs |
| `Attributes.BatchedSparseRecordsAgreeWithIndependentFieldChecks` | 137.710 ms | 1.531 ms |

</details>

### coverage

[Benchmark](../../../modules/ann/benches/coverage.cpp) · [Correctness tests](../../../modules/ann/tests/coverage.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RejectImplicitNegatives/4096` | CPU | 40.84 µs | 3.31 µs | 40.83 µs | 100,292,694 |
| `RejectImplicitNegatives/65536` | CPU | 635.37 µs | 21.92 µs | 635.31 µs | 103,146,974 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Coverage.NoImplicitNegatives` | 55.84 µs | 19.0 ns |
| `Coverage.ScopeAndConflictingEvidence` | 45.88 µs | 260.0 ns |

</details>

### edit

[Benchmark](../../../modules/ann/benches/edit.cpp) · [Correctness tests](../../../modules/ann/tests/edit.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PreviewRelabelBatch/256` | CPU | 133.75 µs | 1.37 µs | 133.74 µs | 1,914,015 |
| `PreviewRelabelBatch/4096` | CPU | 4.141 ms | 602.17 µs | 4.141 ms | 989,021 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Edit.SelectedBatchIsAtomicAndReversible` | 104.07 µs | 281.0 ns |
| `Edit.RefusesStaleLockedLossAndInvalidLastRow` | 93.76 µs | 121.0 ns |
| `Edit.LinkAndUnlinkBeforeDeletion` | 86.66 µs | 70.0 ns |
| `Edit.NegativeScopeAndStaleGroupedAcceptance` | 93.91 µs | 310.0 ns |
| `Edit.SparseStrokeAndComponentCorrespondence` | 136.51 µs | 1.30 µs |
| `Edit.DuplicatingAndMovingPreservesOriginalCoordinates` | 98.48 µs | 10.0 ns |
| `Edit.SecondTileFailureCannotPublishTheFirstTileOrOtherRecords` | 117.22 µs | 271.0 ns |

</details>

### object

[Benchmark](../../../modules/ann/benches/object.cpp) · [Correctness tests](../../../modules/ann/tests/object.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ValidateClassifications/4096` | CPU | 633.70 µs | 41.40 µs | 634.15 µs | 6,463,583 |
| `ValidateClassifications/65536` | CPU | 10.415 ms | 624.48 µs | 10.415 ms | 6,292,572 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Object.ClassificationOwnershipAndIdentity` | 38.70 µs | 381.0 ns |
| `Object.ClassSpecificFieldsAndUncertainty` | 49.03 µs | 771.0 ns |
| `Object.HierarchyAndDirectedRelations` | 44.22 µs | 100.0 ns |

</details>

### policy

[Benchmark](../../../modules/ann/benches/policy.cpp) · [Correctness tests](../../../modules/ann/tests/policy.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReplayVisibilityCutoff/4096` | CPU | 129.35 µs | 9.88 µs | 129.34 µs | 31,665,990 |
| `ReplayVisibilityCutoff/65536` | CPU | 2.178 ms | 115.77 µs | 2.179 ms | 30,087,383 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Policy.ReplayTwelveBoxCropAgainstTwoVersions` | 41.92 µs | 430.0 ns |
| `Policy.PartsNeighborsAndMissingEvidence` | 28.80 µs | 120.0 ns |
| `Policy.MirrorSparseLandmarks` | 10.94 µs | 21.0 ns |

</details>

### proposal

[Benchmark](../../../modules/ann/benches/proposal.cpp) · [Correctness tests](../../../modules/ann/tests/proposal.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DeferSuggestions/4096` | CPU | 224.17 µs | 11.23 µs | 224.14 µs | 18,272,164 |
| `DeferSuggestions/65536` | CPU | 3.726 ms | 96.50 µs | 3.726 ms | 17,586,580 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Proposal.DeferralRequiresFreshPromptAndHumanResult` | 20.99 µs | 420.0 ns |
| `Proposal.RejectionsAreScopedAndExact` | 7.30 µs | 69.0 ns |

</details>

### review

[Benchmark](../../../modules/ann/benches/review.cpp) · [Correctness tests](../../../modules/ann/tests/review.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CheckApprovedRevisions/4096` | CPU | 2.04 µs | 109.5 ns | 2.04 µs | 2,011,324,123 |
| `CheckApprovedRevisions/65536` | CPU | 31.98 µs | 2.75 µs | 31.98 µs | 2,048,983,320 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Review.ApprovalIsRevisionSpecificAndRetainsAudit` | 12.19 µs | 200.0 ns |
| `Review.FindingDecisionNeverApproves` | 5.85 µs | 41.0 ns |
| `Review.IndependentPassesRetainMinorityAndReference` | 26.00 µs | 181.0 ns |

</details>

### revision

[Benchmark](../../../modules/ann/benches/revision.cpp) · [Correctness tests](../../../modules/ann/tests/revision.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `UndoRedoBatch/256` | CPU | 31.46 µs | 1.31 µs | 31.46 µs | 16,274,714 |
| `UndoRedoBatch/4096` | CPU | 1.738 ms | 316.51 µs | 1.738 ms | 4,713,256 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Revision.ConcurrentPreviewsAndMonotoneUndo` | 89.37 µs | 470.0 ns |
| `Revision.ForkRetainsUnsavedAuditAndDropsRedo` | 73.86 µs | 331.0 ns |
| `Revision.WholeGestureEvictionAndProtectedHead` | 174.51 µs | 581.0 ns |
| `Revision.RejectsForeignCancelledAndOverflowWithoutPublication` | 143.79 µs | 400.0 ns |
| `Revision.TileGestureUndoAndRedoRoundTrip` | 128.07 µs | 291.0 ns |
| `Revision.HumanAcceptanceReviewCorrectionAndUndo` | 134.14 µs | 570.0 ns |

</details>

### schema

[Benchmark](../../../modules/ann/benches/schema.cpp) · [Correctness tests](../../../modules/ann/tests/schema.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResolveNames/64` | CPU | 6.01 µs | 143.9 ns | 6.02 µs | 10,643,512 |
| `ResolveNames/4096` | CPU | 946.16 µs | 125.24 µs | 946.45 µs | 4,329,064 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Schema.ExactNamesFieldsAndHierarchySurviveSourceDestruction` | 57.29 µs | 2.15 µs |
| `Schema.RejectsCollisionsOrMissingAndCyclicLinks` | 144.58 µs | 16.11 µs |
| `Schema.IndependentDeepForestAndCancellation` | 167.544 ms | 7.163 ms |
| `Schema.SkeletonFlipUsesSourceOrderAndReciprocalPairs` | 113.58 µs | 16.69 µs |

</details>

### schema_preview

[Benchmark](../../../modules/ann/benches/schema_preview.cpp) · [Correctness tests](../../../modules/ann/tests/schema_preview.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PlanSchemaChanges/256` | CPU | 200.58 µs | 13.04 µs | 200.56 µs | 1,276,325 |
| `PlanSchemaChanges/4096` | CPU | 3.120 ms | 122.39 µs | 3.121 ms | 1,312,624 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `SchemaPreview.ExplicitMergeSplitRetirementAndNoNameGuessing` | 106.62 µs | 3.98 µs |
| `SchemaPreview.ReportsOnlyPotentiallyIncompatibleFields` | 126.27 µs | 6.94 µs |
| `SchemaPreview.RejectsAmbiguityAndCancellation` | 63.66 µs | 6.09 µs |

</details>

### shape

[Benchmark](../../../modules/ann/benches/shape.cpp) · [Correctness tests](../../../modules/ann/tests/shape.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PickIndexedBoxes/1024` | CPU | 109.92 µs | 4.77 µs | 109.90 µs | 9,316,139 |
| `PickIndexedBoxes/16384` | CPU | 2.295 ms | 106.77 µs | 2.295 ms | 7,138,392 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Shape.BoundedHitIndexPreservesHolesAndInstanceOverlap` | 139.02 µs | 2.90 µs |
| `Shape.PanopticRequiresSeparateSegmentsAndCells` | 33.83 µs | 200.0 ns |
| `Shape.OriginalElementIdentityAndExplicitLoss` | 17.69 µs | 121.0 ns |
| `Shape.RequiredLandmarkAndCalibrationAreChecked` | 25.73 µs | 80.0 ns |

</details>

### track

[Benchmark](../../../modules/ann/benches/track.cpp) · [Correctness tests](../../../modules/ann/tests/track.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `InterpolateKeyframes/4096` | CPU | 346.54 µs | 13.12 µs | 346.52 µs | 11,819,539 |
| `InterpolateKeyframes/65536` | CPU | 5.743 ms | 167.02 µs | 5.743 ms | 11,410,634 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Track.TimeNotFrameIndexAndExactSource` | 18.48 µs | 91.0 ns |
| `Track.CorrectionInvalidatesOnlyNeighbors` | 43.89 µs | 50.0 ns |
| `Track.LineageAndProtectedCollision` | 20.69 µs | 300.0 ns |
| `Track.SpatialInterpolationAndUnsupportedTopology` | 13.13 µs | 371.0 ns |

</details>

### visibility

[Benchmark](../../../modules/ann/benches/visibility.cpp) · [Correctness tests](../../../modules/ann/tests/visibility.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResolveProjectedVisibility/4096` | CPU | 22.72 µs | 837.3 ns | 22.72 µs | 180,252,446 |
| `ResolveProjectedVisibility/65536` | CPU | 733.23 µs | 12.31 µs | 733.24 µs | 89,379,705 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Visibility.FourViewsOneObjectAndPinnedManualEvidence` | 8.39 µs | 160.0 ns |
| `Visibility.LandmarkScopeAndUnknownEvidence` | 14.65 µs | 491.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)
