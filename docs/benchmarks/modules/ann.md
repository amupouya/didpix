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
| `FindAttributeFields/4096` | CPU | 160.33 µs | 5.21 µs | 160.57 µs | 25,547,477 |
| `FindAttributeFields/65536` | CPU | 4.078 ms | 91.93 µs | 4.078 ms | 16,071,963 |

<details>
<summary>Debug scenarios (9)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Attributes.OwnsDefinitionsAndSortsExactKeys` | 45.80 µs | 7.78 µs |
| `Attributes.RejectsInvalidDefinitionsBeforeUse` | 173.68 µs | 7.74 µs |
| `Attributes.PreservesExactValuesAndReportsOnlyInvalidMiddleRow` | 52.31 µs | 9.00 µs |
| `Attributes.PresenceIsIndependentOfLengthAndValue` | 11.77 µs | 1.17 µs |
| `Attributes.OrderedRowsAcceptBoundariesWithoutNumericCoercion` | 39.41 µs | 5.00 µs |
| `Attributes.ChoicesAndNumericAllowedSets` | 37.72 µs | 6.55 µs |
| `Attributes.DiagnosticLimitNeverConvertsAnErrorIntoSuccess` | 10.30 µs | 40.0 ns |
| `Attributes.InputLimitsIncludeUnknownAndDuplicateValues` | 41.01 µs | 8.46 µs |
| `Attributes.BatchedSparseRecordsAgreeWithIndependentFieldChecks` | 129.816 ms | 10.308 ms |

</details>

### coverage

[Benchmark](../../../modules/ann/benches/coverage.cpp) · [Correctness tests](../../../modules/ann/tests/coverage.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RejectImplicitNegatives/4096` | CPU | 25.65 µs | 982.8 ns | 25.64 µs | 159,706,604 |
| `RejectImplicitNegatives/65536` | CPU | 458.29 µs | 13.66 µs | 458.25 µs | 143,002,181 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Coverage.NoImplicitNegatives` | 47.82 µs | 911.0 ns |
| `Coverage.ScopeAndConflictingEvidence` | 40.09 µs | 891.0 ns |

</details>

### edit

[Benchmark](../../../modules/ann/benches/edit.cpp) · [Correctness tests](../../../modules/ann/tests/edit.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PreviewRelabelBatch/256` | CPU | 101.26 µs | 11.06 µs | 101.36 µs | 2,528,169 |
| `PreviewRelabelBatch/4096` | CPU | 3.098 ms | 211.78 µs | 3.098 ms | 1,322,206 |

<details>
<summary>Debug scenarios (7)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Edit.SelectedBatchIsAtomicAndReversible` | 101.51 µs | 5.97 µs |
| `Edit.RefusesStaleLockedLossAndInvalidLastRow` | 101.96 µs | 18.23 µs |
| `Edit.LinkAndUnlinkBeforeDeletion` | 81.55 µs | 2.79 µs |
| `Edit.NegativeScopeAndStaleGroupedAcceptance` | 103.92 µs | 7.96 µs |
| `Edit.SparseStrokeAndComponentCorrespondence` | 146.99 µs | 7.13 µs |
| `Edit.DuplicatingAndMovingPreservesOriginalCoordinates` | 97.39 µs | 2.05 µs |
| `Edit.SecondTileFailureCannotPublishTheFirstTileOrOtherRecords` | 133.29 µs | 1.47 µs |

</details>

### object

[Benchmark](../../../modules/ann/benches/object.cpp) · [Correctness tests](../../../modules/ann/tests/object.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ValidateClassifications/4096` | CPU | 404.52 µs | 5.20 µs | 404.47 µs | 10,125,601 |
| `ValidateClassifications/65536` | CPU | 6.689 ms | 79.56 µs | 6.689 ms | 9,797,292 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Object.ClassificationOwnershipAndIdentity` | 33.58 µs | 942.0 ns |
| `Object.ClassSpecificFieldsAndUncertainty` | 45.93 µs | 2.60 µs |
| `Object.HierarchyAndDirectedRelations` | 37.97 µs | 319.0 ns |

</details>

### policy

[Benchmark](../../../modules/ann/benches/policy.cpp) · [Correctness tests](../../../modules/ann/tests/policy.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReplayVisibilityCutoff/4096` | CPU | 107.90 µs | 2.29 µs | 107.90 µs | 37,959,917 |
| `ReplayVisibilityCutoff/65536` | CPU | 1.799 ms | 28.88 µs | 1.799 ms | 36,436,836 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Policy.ReplayTwelveBoxCropAgainstTwoVersions` | 36.57 µs | 571.0 ns |
| `Policy.PartsNeighborsAndMissingEvidence` | 25.73 µs | 50.0 ns |
| `Policy.MirrorSparseLandmarks` | 9.99 µs | 70.0 ns |

</details>

### proposal

[Benchmark](../../../modules/ann/benches/proposal.cpp) · [Correctness tests](../../../modules/ann/tests/proposal.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DeferSuggestions/4096` | CPU | 135.40 µs | 9.57 µs | 135.39 µs | 30,250,930 |
| `DeferSuggestions/65536` | CPU | 2.208 ms | 164.08 µs | 2.208 ms | 29,676,123 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Proposal.DeferralRequiresFreshPromptAndHumanResult` | 23.73 µs | 121.0 ns |
| `Proposal.RejectionsAreScopedAndExact` | 8.88 µs | 532.0 ns |

</details>

### review

[Benchmark](../../../modules/ann/benches/review.cpp) · [Correctness tests](../../../modules/ann/tests/review.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CheckApprovedRevisions/4096` | CPU | 1.50 µs | 31.4 ns | 1.50 µs | 2,730,157,956 |
| `CheckApprovedRevisions/65536` | CPU | 23.90 µs | 672.4 ns | 23.90 µs | 2,741,631,057 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Review.ApprovalIsRevisionSpecificAndRetainsAudit` | 10.40 µs | 31.0 ns |
| `Review.FindingDecisionNeverApproves` | 5.37 µs | 69.0 ns |
| `Review.IndependentPassesRetainMinorityAndReference` | 22.31 µs | 100.0 ns |

</details>

### revision

[Benchmark](../../../modules/ann/benches/revision.cpp) · [Correctness tests](../../../modules/ann/tests/revision.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `UndoRedoBatch/256` | CPU | 24.87 µs | 666.0 ns | 24.89 µs | 20,588,472 |
| `UndoRedoBatch/4096` | CPU | 1.152 ms | 96.45 µs | 1.152 ms | 7,109,432 |

<details>
<summary>Debug scenarios (6)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Revision.ConcurrentPreviewsAndMonotoneUndo` | 78.40 µs | 661.0 ns |
| `Revision.ForkRetainsUnsavedAuditAndDropsRedo` | 65.77 µs | 622.0 ns |
| `Revision.WholeGestureEvictionAndProtectedHead` | 149.41 µs | 462.0 ns |
| `Revision.RejectsForeignCancelledAndOverflowWithoutPublication` | 127.08 µs | 561.0 ns |
| `Revision.TileGestureUndoAndRedoRoundTrip` | 110.41 µs | 3.35 µs |
| `Revision.HumanAcceptanceReviewCorrectionAndUndo` | 117.64 µs | 4.66 µs |

</details>

### schema

[Benchmark](../../../modules/ann/benches/schema.cpp) · [Correctness tests](../../../modules/ann/tests/schema.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResolveNames/64` | CPU | 4.58 µs | 342.6 ns | 4.58 µs | 13,983,144 |
| `ResolveNames/4096` | CPU | 600.85 µs | 21.55 µs | 600.84 µs | 6,817,021 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Schema.ExactNamesFieldsAndHierarchySurviveSourceDestruction` | 46.48 µs | 100.0 ns |
| `Schema.RejectsCollisionsOrMissingAndCyclicLinks` | 105.59 µs | 1.96 µs |
| `Schema.IndependentDeepForestAndCancellation` | 131.466 ms | 14.219 ms |
| `Schema.SkeletonFlipUsesSourceOrderAndReciprocalPairs` | 101.15 µs | 3.95 µs |

</details>

### schema_preview

[Benchmark](../../../modules/ann/benches/schema_preview.cpp) · [Correctness tests](../../../modules/ann/tests/schema_preview.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PlanSchemaChanges/256` | CPU | 134.20 µs | 12.05 µs | 134.19 µs | 1,907,587 |
| `PlanSchemaChanges/4096` | CPU | 2.335 ms | 3.82 µs | 2.335 ms | 1,754,454 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `SchemaPreview.ExplicitMergeSplitRetirementAndNoNameGuessing` | 91.26 µs | 1.60 µs |
| `SchemaPreview.ReportsOnlyPotentiallyIncompatibleFields` | 94.84 µs | 7.00 µs |
| `SchemaPreview.RejectsAmbiguityAndCancellation` | 48.20 µs | 180.0 ns |

</details>

### shape

[Benchmark](../../../modules/ann/benches/shape.cpp) · [Correctness tests](../../../modules/ann/tests/shape.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PickIndexedBoxes/1024` | CPU | 83.42 µs | 4.00 µs | 83.41 µs | 12,275,914 |
| `PickIndexedBoxes/16384` | CPU | 1.646 ms | 152.33 µs | 1.646 ms | 9,956,522 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Shape.BoundedHitIndexPreservesHolesAndInstanceOverlap` | 113.91 µs | 10.19 µs |
| `Shape.PanopticRequiresSeparateSegmentsAndCells` | 27.19 µs | 120.0 ns |
| `Shape.OriginalElementIdentityAndExplicitLoss` | 15.89 µs | 1.35 µs |
| `Shape.RequiredLandmarkAndCalibrationAreChecked` | 21.53 µs | 871.0 ns |

</details>

### track

[Benchmark](../../../modules/ann/benches/track.cpp) · [Correctness tests](../../../modules/ann/tests/track.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `InterpolateKeyframes/4096` | CPU | 264.73 µs | 3.56 µs | 264.70 µs | 15,472,483 |
| `InterpolateKeyframes/65536` | CPU | 4.344 ms | 419.26 µs | 4.344 ms | 15,087,341 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Track.TimeNotFrameIndexAndExactSource` | 13.77 µs | 471.0 ns |
| `Track.CorrectionInvalidatesOnlyNeighbors` | 32.23 µs | 501.0 ns |
| `Track.LineageAndProtectedCollision` | 15.90 µs | 441.0 ns |
| `Track.SpatialInterpolationAndUnsupportedTopology` | 9.56 µs | 180.0 ns |

</details>

### visibility

[Benchmark](../../../modules/ann/benches/visibility.cpp) · [Correctness tests](../../../modules/ann/tests/visibility.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ResolveProjectedVisibility/4096` | CPU | 17.78 µs | 2.31 µs | 17.78 µs | 230,373,581 |
| `ResolveProjectedVisibility/65536` | CPU | 872.81 µs | 72.56 µs | 872.81 µs | 75,086,450 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Visibility.FourViewsOneObjectAndPinnedManualEvidence` | 7.41 µs | 290.0 ns |
| `Visibility.LandmarkScopeAndUnknownEvidence` | 12.25 µs | 230.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)
