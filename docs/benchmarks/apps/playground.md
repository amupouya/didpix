# playground · workflows

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/workflows.md) · [Component](../../../apps/playground)

**12 file pairs · 24 Release cases · 32 Debug scenarios**

Recipe execution, preview, comparison and spatial alignment. A preview measures selected pixels and its required context.

## Measurements

[align](#align) · [batch](#batch) · [diff](#diff) · [export](#export) · [labels](#labels) · [output](#output) · [plan](#plan) · [preset](#preset) · [preview](#preview) · [recipe](#recipe) · [run](#run) · [spatial](#spatial)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### align

[Benchmark](../../../apps/playground/benches/align.cpp) · [Correctness tests](../../../apps/playground/tests/align.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ProjectLidarSweep/65536` | CPU | 3.262 ms | 69.29 µs | 3.262 ms | 20,091,250 |
| `ProjectLidarSweep/1048576` | CPU | 76.112 ms | 398.23 µs | 76.112 ms | 13,776,759 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Align.CameraHistoryAndMissingProjectionEvidence` | 70.27 µs | 1.33 µs |
| `Align.DepthHolesAndOriginalPixels` | 26.22 µs | 592.0 ns |

</details>

### batch

[Benchmark](../../../apps/playground/benches/batch.cpp) · [Correctness tests](../../../apps/playground/tests/batch.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CropBatch/256` | CPU | 1.715 ms | 18.67 µs | 1.715 ms | 149,310 |
| `CropBatch/4096` | CPU | 28.491 ms | 1.268 ms | 29.230 ms | 143,767 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Batch.MixedInputsRetainOrderAndFailureEvidence` | 72.82 µs | 10.79 µs |
| `Batch.RespectLimitsStopAndCallbackFailures` | 34.66 µs | 210.0 ns |

</details>

### diff

[Benchmark](../../../apps/playground/benches/diff.cpp) · [Correctness tests](../../../apps/playground/tests/diff.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CompareROI/32` | CPU | 7.01 µs | 285.8 ns | 7.01 µs | 146,132,485 |
| `CompareROI/256` | CPU | 171.21 µs | 4.80 µs | 171.19 µs | 382,788,840 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Diff.LocalEqualizationDiffersFromFullReplay` | 91.08 µs | 1.14 µs |
| `Diff.PlanarChannelsAndBoundedOutput` | 51.43 µs | 1.62 µs |
| `Diff.MultiStageHaloAndStridedFloatPixels` | 94.50 µs | 1.43 µs |
| `Diff.SixteenBitPreviewPreservesLowBitsAndTheFullUnsignedRange` | 59.57 µs | 1.99 µs |

</details>

### export

[Benchmark](../../../apps/playground/benches/export.cpp) · [Correctness tests](../../../apps/playground/tests/export.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ExportOpenCvChain/128` | CPU | 103.01 µs | 1.91 µs | 103.00 µs | 1,242,598 |
| `ExportOpenCvChain/2048` | CPU | 1.624 ms | 20.79 µs | 1.624 ms | 1,261,361 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Export.PreserveChannelsOrderAndParameters` | 55.81 µs | 3.70 µs |
| `Export.ReportAllBlockersAndNeverEmitPartialCode` | 19.12 µs | 39.0 ns |
| `Export.PhotometricAndBinaryEffectsKeepTheirOrderAndExactParameters` | 84.06 µs | 442.0 ns |

</details>

### labels

[Benchmark](../../../apps/playground/benches/labels.cpp) · [Correctness tests](../../../apps/playground/tests/labels.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ClipBoxLabels/4096` | CPU | 1.315 ms | 54.08 µs | 1.315 ms | 3,115,805 |
| `ClipBoxLabels/65536` | CPU | 23.910 ms | 665.46 µs | 23.911 ms | 2,740,917 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Labels.CroppedObjectsStayLostAfterPadding` | 71.58 µs | 961.0 ns |
| `Labels.RefuseStaleAttachmentsEvenOnIdentity` | 22.70 µs | 361.0 ns |
| `Labels.CancelBeforeCopyingUnchangedShapes` | 13.79 µs | 150.0 ns |

</details>

### output

[Benchmark](../../../apps/playground/benches/output.cpp) · [Correctness tests](../../../apps/playground/tests/output.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RenderFromOriginal/512` | CPU | 312.20 µs | 10.43 µs | 312.17 µs | 839,672,608 |
| `RenderFromOriginal/2048` | CPU | 4.925 ms | 49.57 µs | 4.926 ms | 851,634,350 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Output.ReplayFullOriginalAfterApproximatePreview` | 61.49 µs | 1.76 µs |
| `Output.RejectRewrappedFullPreviewAndChangedInputBehindResize` | 57.62 µs | 5.87 µs |

</details>

### plan

[Benchmark](../../../apps/playground/benches/plan.cpp) · [Correctness tests](../../../apps/playground/tests/plan.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PlanFilterChain/128` | CPU | 5.74 µs | 106.4 ns | 5.74 µs | 22,307,078 |
| `PlanFilterChain/2048` | CPU | 88.27 µs | 1.46 µs | 88.27 µs | 23,200,416 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Plan.ResolveDisabledStepsAndWorkspace` | 52.19 µs | 2.46 µs |
| `Plan.ValidateDependenciesBeforeProcessing` | 66.23 µs | 230.0 ns |

</details>

### preset

[Benchmark](../../../apps/playground/benches/preset.cpp) · [Correctness tests](../../../apps/playground/tests/preset.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadBlurPreset/128` | CPU | 16.06 µs | 300.5 ns | 16.06 µs | 7,970,946 |
| `ReadBlurPreset/2048` | CPU | 263.25 µs | 7.97 µs | 263.24 µs | 7,779,532 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Preset.ParseIndependentExampleAndPreserveSettings` | 41.64 µs | 3.29 µs |
| `Preset.RejectUnknownAndTruncatedInputs` | 46.91 µs | 1.66 µs |
| `Preset.PreservePerspectiveAndLookupTables` | 283.12 µs | 16.31 µs |
| `Preset.GeometryAndEffectsRetainExplicitWireSettings` | 181.70 µs | 5.47 µs |

</details>

### preview

[Benchmark](../../../apps/playground/benches/preview.cpp) · [Correctness tests](../../../apps/playground/tests/preview.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RenderLocalBlur/512` | CPU | 67.46 µs | 353.7 ns | 67.51 µs | 971,461,467 |
| `RenderLocalBlur/2048` | CPU | 1.108 ms | 28.58 µs | 1.109 ms | 945,971,629 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Preview.LocalHaloIncludesNeighborAndFitsTileBudget` | 47.84 µs | 220.0 ns |
| `Preview.GlobalEffectsAndWarpKeepDistinctSupportRules` | 72.97 µs | 6.78 µs |

</details>

### recipe

[Benchmark](../../../apps/playground/benches/recipe.cpp) · [Correctness tests](../../../apps/playground/tests/recipe.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MoveLastStage/128` | CPU | 3.03 µs | 90.2 ns | 3.03 µs | 42,204,105 |
| `MoveLastStage/2048` | CPU | 52.93 µs | 1.13 µs | 52.93 µs | 38,690,737 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Recipe.EditsKeepStableIdsAndOriginalRevision` | 32.89 µs | 621.0 ns |
| `Recipe.RejectAmbiguousOrUnboundedEdits` | 31.94 µs | 801.0 ns |

</details>

### run

[Benchmark](../../../apps/playground/benches/run.cpp) · [Correctness tests](../../../apps/playground/tests/run.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ThresholdImage/512` | CPU | 24.18 µs | 970.2 ns | 24.18 µs | 10,841,260,883 |
| `ThresholdImage/2048` | CPU | 944.37 µs | 57.94 µs | 944.53 µs | 4,441,372,157 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Run.InspectCropThresholdAndTerminalNormalization` | 65.62 µs | 1.98 µs |
| `Run.IdentitySkipsRowPaddingAndHonorsCancellation` | 22.53 µs | 772.0 ns |
| `Run.PreservePaddingAndMapPerspectivePixelCenters` | 63.97 µs | 4.21 µs |
| `Run.ConstantColorAndZeroEdgesThroughPhotometricChain` | 189.51 µs | 10.81 µs |

</details>

### spatial

[Benchmark](../../../apps/playground/benches/spatial.cpp) · [Correctness tests](../../../apps/playground/tests/spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `TransformPointSweep/65536` | CPU | 1.737 ms | 26.82 µs | 1.737 ms | 37,726,686 |
| `TransformPointSweep/1048576` | CPU | 27.894 ms | 859.04 µs | 27.893 ms | 37,591,912 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Spatial.ClipDisplayInTargetFrameAndRetainPhysicalLabel` | 33.46 µs | 150.0 ns |
| `Spatial.RecoverAllOriginalIdsFromOneVoxel` | 27.35 µs | 481.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)
