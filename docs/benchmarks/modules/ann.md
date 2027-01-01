# ann · modules

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**13 file pairs · 29 kernel cases · 56 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>attr.cpp · 2 kernels · 9 scenarios</summary>

[Benchmark](../../../modules/ann/benches/attr.cpp) · [Tests](../../../modules/ann/tests/attr.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `FindAttributeFields/4096` | cpu | 153.022 µs | 2.623 µs | 152.991 µs | 26,767,446.0 |
| `FindAttributeFields/65536` | cpu | 4.238 ms | 120.920 µs | 4.238 ms | 15,462,144.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Attributes.OwnsDefinitionsAndSortsExactKeys` | 38.763 µs | 4.779 µs |
| `Attributes.RejectsInvalidDefinitionsBeforeUse` | 146.556 µs | 2.273 µs |
| `Attributes.PreservesExactValuesAndReportsOnlyInvalidMiddleRow` | 39.785 µs | 3.556 µs |
| `Attributes.PresenceIsIndependentOfLengthAndValue` | 9.488 µs | 111.000 ns |
| `Attributes.OrderedRowsAcceptBoundariesWithoutNumericCoercion` | 33.333 µs | 1.052 µs |
| `Attributes.ChoicesAndNumericAllowedSets` | 38.622 µs | 1.193 µs |
| `Attributes.DiagnosticLimitNeverConvertsAnErrorIntoSuccess` | 9.598 µs | 30.000 ns |
| `Attributes.InputLimitsIncludeUnknownAndDuplicateValues` | 31.730 µs | 1.011 µs |
| `Attributes.BatchedSparseRecordsAgreeWithIndependentFieldChecks` | 113.005 ms | 1.893 ms |

</details>

<details>
<summary>coverage.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/ann/benches/coverage.cpp) · [Tests](../../../modules/ann/tests/coverage.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RejectImplicitNegatives/4096` | cpu | 27.923 µs | 1.192 µs | 27.921 µs | 146,691,001.3 |
| `RejectImplicitNegatives/65536` | cpu | 478.565 µs | 45.459 µs | 478.518 µs | 136,942,704.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Coverage.NoImplicitNegatives` | 42.620 µs | 40.000 ns |
| `Coverage.ScopeAndConflictingEvidence` | 35.026 µs | 220.000 ns |

</details>

<details>
<summary>edit.cpp · 5 kernels · 11 scenarios</summary>

[Benchmark](../../../modules/ann/benches/edit.cpp) · [Tests](../../../modules/ann/tests/edit.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PreviewRelabelBatch/256` | cpu | 101.719 µs | 6.466 µs | 101.711 µs | 2,516,726.7 |
| `PreviewRelabelBatch/4096` | cpu | 4.146 ms | 383.441 µs | 4.146 ms | 987,934.4 |
| `PreviewFirstAnswers/1` | cpu | 195.891 ns | 6.524 ns | 195.860 ns | 5,104,892.1 |
| `PreviewFirstAnswers/100` | cpu | 18.302 µs | 3.796 µs | 18.300 µs | 5,463,871.5 |
| `PreviewFirstAnswers/10000` | cpu | 4.372 ms | 123.242 µs | 4.372 ms | 2,287,511.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Edit.SelectedBatchIsAtomicAndReversible` | 85.261 µs | 1.122 µs |
| `Edit.RefusesStaleLockedLossAndInvalidLastRow` | 76.655 µs | 471.000 ns |
| `Edit.LinkAndUnlinkBeforeDeletion` | 73.048 µs | 461.000 ns |
| `Edit.FirstAnswerPreservesInboxAndRestoresAbsence` | 59.632 µs | 1.843 µs |
| `Edit.FailedFirstAnswerLeavesNoTrace` | 111.050 µs | 281.000 ns |
| `Edit.NewProposalCapacityAndRevisionAreRechecked` | 75.423 µs | 301.000 ns |
| `Edit.RedoCannotStealAnotherDecisionsSlot` | 61.375 µs | 320.000 ns |
| `Edit.NegativeScopeAndStaleGroupedAcceptance` | 78.969 µs | 471.000 ns |
| `Edit.SparseStrokeAndComponentCorrespondence` | 114.907 µs | 1.343 µs |
| `Edit.DuplicatingAndMovingPreservesOriginalCoordinates` | 95.891 µs | 9.307 µs |
| `Edit.SecondTileFailureCannotPublishTheFirstTileOrOtherRecords` | 98.196 µs | 1.694 µs |

</details>

<details>
<summary>object.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/ann/benches/object.cpp) · [Tests](../../../modules/ann/tests/object.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ValidateClassifications/4096` | cpu | 457.485 µs | 33.727 µs | 457.444 µs | 8,953,305.9 |
| `ValidateClassifications/65536` | cpu | 6.277 ms | 155.100 µs | 6.283 ms | 10,439,949.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Object.ClassificationOwnershipAndIdentity` | 31.209 µs | 862.000 ns |
| `Object.ClassSpecificFieldsAndUncertainty` | 39.224 µs | 1.272 µs |
| `Object.HierarchyAndDirectedRelations` | 34.295 µs | 551.000 ns |

</details>

<details>
<summary>policy.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/ann/benches/policy.cpp) · [Tests](../../../modules/ann/tests/policy.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReplayVisibilityCutoff/4096` | cpu | 103.932 µs | 1.198 µs | 103.921 µs | 39,410,561.3 |
| `ReplayVisibilityCutoff/65536` | cpu | 1.839 ms | 22.308 µs | 1.840 ms | 35,643,650.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Policy.ReplayTwelveBoxCropAgainstTwoVersions` | 32.692 µs | 531.000 ns |
| `Policy.PartsNeighborsAndMissingEvidence` | 23.114 µs | 50.000 ns |
| `Policy.MirrorSparseLandmarks` | 8.806 µs | 21.000 ns |

</details>

<details>
<summary>proposal.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/ann/benches/proposal.cpp) · [Tests](../../../modules/ann/tests/proposal.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DeferSuggestions/4096` | cpu | 122.173 µs | 2.131 µs | 122.142 µs | 33,526,102.5 |
| `DeferSuggestions/65536` | cpu | 1.985 ms | 133.977 µs | 1.984 ms | 33,021,524.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Proposal.DeferralRequiresFreshPromptAndHumanResult` | 15.759 µs | 80.000 ns |
| `Proposal.RejectionsAreScopedAndExact` | 5.420 µs | 10.000 ns |

</details>

<details>
<summary>review.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/ann/benches/review.cpp) · [Tests](../../../modules/ann/tests/review.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CheckApprovedRevisions/4096` | cpu | 1.445 µs | 164.848 ns | 1.445 µs | 2,834,345,532.2 |
| `CheckApprovedRevisions/65536` | cpu | 21.877 µs | 313.250 ns | 21.871 µs | 2,995,671,771.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Review.ApprovalIsRevisionSpecificAndRetainsAudit` | 9.518 µs | 311.000 ns |
| `Review.FindingDecisionNeverApproves` | 4.338 µs | 10.000 ns |
| `Review.IndependentPassesRetainMinorityAndReference` | 19.316 µs | 109.000 ns |

</details>

<details>
<summary>revision.cpp · 2 kernels · 6 scenarios</summary>

[Benchmark](../../../modules/ann/benches/revision.cpp) · [Tests](../../../modules/ann/tests/revision.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `UndoRedoBatch/256` | cpu | 24.268 µs | 604.236 ns | 24.266 µs | 21,098,005.5 |
| `UndoRedoBatch/4096` | cpu | 1.407 ms | 81.787 µs | 1.407 ms | 5,824,181.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Revision.ConcurrentPreviewsAndMonotoneUndo` | 77.737 µs | 5.591 µs |
| `Revision.ForkRetainsUnsavedAuditAndDropsRedo` | 64.391 µs | 3.666 µs |
| `Revision.WholeGestureEvictionAndProtectedHead` | 168.598 µs | 502.000 ns |
| `Revision.RejectsForeignCancelledAndOverflowWithoutPublication` | 123.564 µs | 1.072 µs |
| `Revision.TileGestureUndoAndRedoRoundTrip` | 109.326 µs | 991.000 ns |
| `Revision.HumanAcceptanceReviewCorrectionAndUndo` | 133.301 µs | 13.606 µs |

</details>

<details>
<summary>schema.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/ann/benches/schema.cpp) · [Tests](../../../modules/ann/tests/schema.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ResolveNames/64` | cpu | 4.693 µs | 180.037 ns | 4.696 µs | 13,638,338.6 |
| `ResolveNames/4096` | cpu | 665.705 µs | 43.214 µs | 665.674 µs | 6,152,877.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Schema.ExactNamesFieldsAndHierarchySurviveSourceDestruction` | 42.019 µs | 331.000 ns |
| `Schema.RejectsCollisionsOrMissingAndCyclicLinks` | 108.585 µs | 12.063 µs |
| `Schema.IndependentDeepForestAndCancellation` | 119.307 ms | 4.633 ms |
| `Schema.SkeletonFlipUsesSourceOrderAndReciprocalPairs` | 79.040 µs | 1.664 µs |

</details>

<details>
<summary>schema_preview.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../modules/ann/benches/schema_preview.cpp) · [Tests](../../../modules/ann/tests/schema_preview.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PlanSchemaChanges/256` | cpu | 137.988 µs | 10.236 µs | 137.974 µs | 1,855,238.3 |
| `PlanSchemaChanges/4096` | cpu | 2.232 ms | 179.546 µs | 2.232 ms | 1,835,461.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `SchemaPreview.ExplicitMergeSplitRetirementAndNoNameGuessing` | 78.638 µs | 671.000 ns |
| `SchemaPreview.ReportsOnlyPotentiallyIncompatibleFields` | 89.499 µs | 1.653 µs |
| `SchemaPreview.RejectsAmbiguityAndCancellation` | 44.183 µs | 201.000 ns |

</details>

<details>
<summary>shape.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/ann/benches/shape.cpp) · [Tests](../../../modules/ann/tests/shape.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PickIndexedBoxes/1024` | cpu | 81.711 µs | 6.579 µs | 81.705 µs | 12,531,994.6 |
| `PickIndexedBoxes/16384` | cpu | 1.780 ms | 184.810 µs | 1.780 ms | 9,206,727.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Shape.BoundedHitIndexPreservesHolesAndInstanceOverlap` | 104.357 µs | 972.000 ns |
| `Shape.PanopticRequiresSeparateSegmentsAndCells` | 26.730 µs | 150.000 ns |
| `Shape.OriginalElementIdentityAndExplicitLoss` | 14.768 µs | 251.000 ns |
| `Shape.RequiredLandmarkAndCalibrationAreChecked` | 20.819 µs | 60.000 ns |

</details>

<details>
<summary>track.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../modules/ann/benches/track.cpp) · [Tests](../../../modules/ann/tests/track.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `InterpolateKeyframes/4096` | cpu | 270.237 µs | 20.330 µs | 270.541 µs | 15,157,051.5 |
| `InterpolateKeyframes/65536` | cpu | 4.114 ms | 59.044 µs | 4.114 ms | 15,930,637.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Track.TimeNotFrameIndexAndExactSource` | 13.586 µs | 351.000 ns |
| `Track.CorrectionInvalidatesOnlyNeighbors` | 31.710 µs | 331.000 ns |
| `Track.LineageAndProtectedCollision` | 15.328 µs | 219.000 ns |
| `Track.SpatialInterpolationAndUnsupportedTopology` | 9.999 µs | 441.000 ns |

</details>

<details>
<summary>visibility.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../modules/ann/benches/visibility.cpp) · [Tests](../../../modules/ann/tests/visibility.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ResolveProjectedVisibility/4096` | cpu | 17.327 µs | 1.355 µs | 17.325 µs | 236,390,796.6 |
| `ResolveProjectedVisibility/65536` | cpu | 838.630 µs | 12.236 µs | 838.578 µs | 78,146,471.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Visibility.FourViewsOneObjectAndPinnedManualEvidence` | 6.944 µs | 432.000 ns |
| `Visibility.LandmarkScopeAndUnknownEvidence` | 13.215 µs | 2.174 µs |

</details>

## Earlier measurements
<!-- current:end -->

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
