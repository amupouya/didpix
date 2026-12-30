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
| `ProjectLidarSweep/65536` | CPU | 2.884 ms | 294.17 µs | 2.887 ms | 22,726,466 |
| `ProjectLidarSweep/1048576` | CPU | 66.841 ms | 7.037 ms | 66.837 ms | 15,687,525 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Align.CameraHistoryAndMissingProjectionEvidence` | 72.07 µs | 11.27 µs |
| `Align.DepthHolesAndOriginalPixels` | 27.55 µs | 3.76 µs |

</details>

### batch

[Benchmark](../../../apps/playground/benches/batch.cpp) · [Correctness tests](../../../apps/playground/tests/batch.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CropBatch/256` | CPU | 1.345 ms | 69.89 µs | 1.345 ms | 190,274 |
| `CropBatch/4096` | CPU | 22.199 ms | 1.310 ms | 22.200 ms | 184,511 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Batch.MixedInputsRetainOrderAndFailureEvidence` | 79.36 µs | 15.47 µs |
| `Batch.RespectLimitsStopAndCallbackFailures` | 29.66 µs | 280.0 ns |

</details>

### diff

[Benchmark](../../../apps/playground/benches/diff.cpp) · [Correctness tests](../../../apps/playground/tests/diff.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `CompareROI/32` | CPU | 5.05 µs | 62.5 ns | 5.05 µs | 202,726,920 |
| `CompareROI/256` | CPU | 121.63 µs | 3.05 µs | 121.62 µs | 538,835,262 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Diff.LocalEqualizationDiffersFromFullReplay` | 83.65 µs | 7.19 µs |
| `Diff.PlanarChannelsAndBoundedOutput` | 45.22 µs | 2.71 µs |
| `Diff.MultiStageHaloAndStridedFloatPixels` | 73.94 µs | 7.75 µs |
| `Diff.SixteenBitPreviewPreservesLowBitsAndTheFullUnsignedRange` | 56.33 µs | 7.95 µs |

</details>

### export

[Benchmark](../../../apps/playground/benches/export.cpp) · [Correctness tests](../../../apps/playground/tests/export.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ExportOpenCvChain/128` | CPU | 67.75 µs | 2.70 µs | 67.75 µs | 1,889,240 |
| `ExportOpenCvChain/2048` | CPU | 1.120 ms | 18.91 µs | 1.119 ms | 1,828,441 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Export.PreserveChannelsOrderAndParameters` | 53.56 µs | 2.71 µs |
| `Export.ReportAllBlockersAndNeverEmitPartialCode` | 17.73 µs | 771.0 ns |
| `Export.PhotometricAndBinaryEffectsKeepTheirOrderAndExactParameters` | 79.19 µs | 8.22 µs |

</details>

### labels

[Benchmark](../../../apps/playground/benches/labels.cpp) · [Correctness tests](../../../apps/playground/tests/labels.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ClipBoxLabels/4096` | CPU | 1.092 ms | 63.23 µs | 1.092 ms | 3,750,041 |
| `ClipBoxLabels/65536` | CPU | 20.407 ms | 944.10 µs | 20.408 ms | 3,211,410 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Labels.CroppedObjectsStayLostAfterPadding` | 71.67 µs | 8.06 µs |
| `Labels.RefuseStaleAttachmentsEvenOnIdentity` | 23.61 µs | 3.42 µs |
| `Labels.CancelBeforeCopyingUnchangedShapes` | 13.54 µs | 1.58 µs |

</details>

### output

[Benchmark](../../../apps/playground/benches/output.cpp) · [Correctness tests](../../../apps/playground/tests/output.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RenderFromOriginal/512` | CPU | 235.11 µs | 3.56 µs | 235.09 µs | 1,114,972,920 |
| `RenderFromOriginal/2048` | CPU | 6.220 ms | 1.424 ms | 6.220 ms | 674,283,720 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Output.ReplayFullOriginalAfterApproximatePreview` | 59.09 µs | 7.38 µs |
| `Output.RejectRewrappedFullPreviewAndChangedInputBehindResize` | 48.67 µs | 4.22 µs |

</details>

### plan

[Benchmark](../../../apps/playground/benches/plan.cpp) · [Correctness tests](../../../apps/playground/tests/plan.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `PlanFilterChain/128` | CPU | 4.15 µs | 403.8 ns | 4.15 µs | 30,813,032 |
| `PlanFilterChain/2048` | CPU | 62.65 µs | 2.09 µs | 62.65 µs | 32,687,514 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Plan.ResolveDisabledStepsAndWorkspace` | 44.69 µs | 4.41 µs |
| `Plan.ValidateDependenciesBeforeProcessing` | 63.70 µs | 4.11 µs |

</details>

### preset

[Benchmark](../../../apps/playground/benches/preset.cpp) · [Correctness tests](../../../apps/playground/tests/preset.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReadBlurPreset/128` | CPU | 12.58 µs | 687.5 ns | 12.58 µs | 10,177,015 |
| `ReadBlurPreset/2048` | CPU | 200.09 µs | 12.52 µs | 200.08 µs | 10,235,540 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Preset.ParseIndependentExampleAndPreserveSettings` | 39.52 µs | 1.28 µs |
| `Preset.RejectUnknownAndTruncatedInputs` | 50.45 µs | 5.70 µs |
| `Preset.PreservePerspectiveAndLookupTables` | 204.86 µs | 2.03 µs |
| `Preset.GeometryAndEffectsRetainExplicitWireSettings` | 141.54 µs | 2.83 µs |

</details>

### preview

[Benchmark](../../../apps/playground/benches/preview.cpp) · [Correctness tests](../../../apps/playground/tests/preview.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RenderLocalBlur/512` | CPU | 47.47 µs | 1.13 µs | 47.47 µs | 1,380,467,606 |
| `RenderLocalBlur/2048` | CPU | 883.37 µs | 82.16 µs | 883.34 µs | 1,187,022,153 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Preview.LocalHaloIncludesNeighborAndFitsTileBudget` | 46.00 µs | 1.77 µs |
| `Preview.GlobalEffectsAndWarpKeepDistinctSupportRules` | 59.17 µs | 2.39 µs |

</details>

### recipe

[Benchmark](../../../apps/playground/benches/recipe.cpp) · [Correctness tests](../../../apps/playground/tests/recipe.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MoveLastStage/128` | CPU | 2.23 µs | 33.1 ns | 2.23 µs | 57,361,188 |
| `MoveLastStage/2048` | CPU | 42.90 µs | 902.2 ns | 42.93 µs | 47,743,703 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Recipe.EditsKeepStableIdsAndOriginalRevision` | 29.18 µs | 4.45 µs |
| `Recipe.RejectAmbiguousOrUnboundedEdits` | 26.15 µs | 1.17 µs |

</details>

### run

[Benchmark](../../../apps/playground/benches/run.cpp) · [Correctness tests](../../../apps/playground/tests/run.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ThresholdImage/512` | CPU | 20.53 µs | 1.65 µs | 20.53 µs | 12,766,721,299 |
| `ThresholdImage/2048` | CPU | 995.31 µs | 165.34 µs | 995.28 µs | 4,214,055,012 |

<details>
<summary>Debug scenarios (4)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Run.InspectCropThresholdAndTerminalNormalization` | 64.58 µs | 90.0 ns |
| `Run.IdentitySkipsRowPaddingAndHonorsCancellation` | 18.59 µs | 240.0 ns |
| `Run.PreservePaddingAndMapPerspectivePixelCenters` | 55.81 µs | 1.31 µs |
| `Run.ConstantColorAndZeroEdgesThroughPhotometricChain` | 162.98 µs | 1.83 µs |

</details>

### spatial

[Benchmark](../../../apps/playground/benches/spatial.cpp) · [Correctness tests](../../../apps/playground/tests/spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `TransformPointSweep/65536` | CPU | 1.498 ms | 79.84 µs | 1.498 ms | 43,758,049 |
| `TransformPointSweep/1048576` | CPU | 23.351 ms | 3.382 ms | 23.350 ms | 44,905,858 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Spatial.ClipDisplayInTargetFrameAndRetainPhysicalLabel` | 31.33 µs | 1.23 µs |
| `Spatial.RecoverAllOriginalIdsFromOneVoxel` | 26.56 µs | 1.58 µs |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)
