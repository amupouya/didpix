# playground · workflows

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**12 file pairs · 24 kernel cases · 33 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>align.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/playground/benches/align.cpp) · [Tests](../../../apps/playground/tests/align.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ProjectLidarSweep/65536` | cpu | 3.150 ms | 240.040 µs | 3.149 ms | 20,808,061.9 |
| `ProjectLidarSweep/1048576` | cpu | 65.839 ms | 637.629 µs | 65.840 ms | 15,926,308.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Align.CameraHistoryAndMissingProjectionEvidence` | 54.583 µs | 742.000 ns |
| `Align.DepthHolesAndOriginalPixels` | 20.589 µs | 280.000 ns |

</details>

<details>
<summary>batch.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/playground/benches/batch.cpp) · [Tests](../../../apps/playground/tests/batch.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CropBatch/256` | cpu | 1.435 ms | 209.724 µs | 1.435 ms | 178,383.7 |
| `CropBatch/4096` | cpu | 22.959 ms | 4.650 ms | 22.960 ms | 178,407.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Batch.MixedInputsRetainOrderAndFailureEvidence` | 48.972 µs | 372.000 ns |
| `Batch.RespectLimitsStopAndCallbackFailures` | 26.440 µs | 601.000 ns |

</details>

<details>
<summary>diff.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/playground/benches/diff.cpp) · [Tests](../../../apps/playground/tests/diff.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CompareROI/32` | cpu | 5.737 µs | 307.386 ns | 5.740 µs | 178,487,726.0 |
| `CompareROI/256` | cpu | 148.513 µs | 7.614 µs | 148.653 µs | 441,282,260.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Diff.LocalEqualizationDiffersFromFullReplay` | 67.938 µs | 1.052 µs |
| `Diff.PlanarChannelsAndBoundedOutput` | 39.114 µs | 1.814 µs |
| `Diff.MultiStageHaloAndStridedFloatPixels` | 58.020 µs | 720.000 ns |
| `Diff.SixteenBitPreviewPreservesLowBitsAndTheFullUnsignedRange` | 43.091 µs | 561.000 ns |

</details>

<details>
<summary>export.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/playground/benches/export.cpp) · [Tests](../../../apps/playground/tests/export.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ExportOpenCvChain/128` | cpu | 68.702 µs | 963.269 ns | 68.696 µs | 1,863,116.1 |
| `ExportOpenCvChain/2048` | cpu | 1.257 ms | 90.762 µs | 1.257 ms | 1,628,886.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Export.PreserveChannelsOrderAndParameters` | 40.716 µs | 1.103 µs |
| `Export.ReportAllBlockersAndNeverEmitPartialCode` | 14.027 µs | 290.000 ns |
| `Export.PhotometricAndBinaryEffectsKeepTheirOrderAndExactParameters` | 59.032 µs | 390.000 ns |

</details>

<details>
<summary>labels.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/playground/benches/labels.cpp) · [Tests](../../../apps/playground/tests/labels.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ClipBoxLabels/4096` | cpu | 1.145 ms | 251.710 µs | 1.145 ms | 3,578,083.9 |
| `ClipBoxLabels/65536` | cpu | 16.932 ms | 1.206 ms | 16.933 ms | 3,870,451.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Labels.CroppedObjectsStayLostAfterPadding` | 55.855 µs | 341.000 ns |
| `Labels.RefuseStaleAttachmentsEvenOnIdentity` | 17.934 µs | 50.000 ns |
| `Labels.CancelBeforeCopyingUnchangedShapes` | 10.620 µs | 231.000 ns |

</details>

<details>
<summary>output.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/playground/benches/output.cpp) · [Tests](../../../apps/playground/tests/output.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RenderFromOriginal/512` | cpu | 277.762 µs | 79.036 µs | 277.752 µs | 943,772,784.9 |
| `RenderFromOriginal/2048` | cpu | 6.901 ms | 1.723 ms | 6.909 ms | 607,787,433.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Output.ReplayFullOriginalAfterApproximatePreview` | 44.184 µs | 973.000 ns |
| `Output.RejectRewrappedFullPreviewAndChangedInputBehindResize` | 39.184 µs | 211.000 ns |

</details>

<details>
<summary>plan.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/playground/benches/plan.cpp) · [Tests](../../../apps/playground/tests/plan.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PlanFilterChain/128` | cpu | 4.267 µs | 23.793 ns | 4.266 µs | 29,999,087.6 |
| `PlanFilterChain/2048` | cpu | 64.459 µs | 918.811 ns | 64.453 µs | 31,772,222.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Plan.ResolveDisabledStepsAndWorkspace` | 38.052 µs | 281.000 ns |
| `Plan.ValidateDependenciesBeforeProcessing` | 49.884 µs | 551.000 ns |

</details>

<details>
<summary>preset.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/playground/benches/preset.cpp) · [Tests](../../../apps/playground/tests/preset.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReadBlurPreset/128` | cpu | 11.072 µs | 46.129 ns | 11.072 µs | 11,560,331.4 |
| `ReadBlurPreset/2048` | cpu | 181.190 µs | 2.027 µs | 181.176 µs | 11,303,066.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Preset.ParseIndependentExampleAndPreserveSettings` | 29.235 µs | 2.745 µs |
| `Preset.RejectUnknownAndTruncatedInputs` | 34.114 µs | 1.703 µs |
| `Preset.PreservePerspectiveAndLookupTables` | 157.577 µs | 250.000 ns |
| `Preset.GeometryAndEffectsRetainExplicitWireSettings` | 114.286 µs | 671.000 ns |

</details>

<details>
<summary>preview.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/playground/benches/preview.cpp) · [Tests](../../../apps/playground/tests/preview.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RenderLocalBlur/512` | cpu | 43.493 µs | 2.419 µs | 43.490 µs | 1,506,803,616.8 |
| `RenderLocalBlur/2048` | cpu | 804.545 µs | 40.021 µs | 804.502 µs | 1,303,315,256.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Preview.LocalHaloIncludesNeighborAndFitsTileBudget` | 37.971 µs | 1.252 µs |
| `Preview.GlobalEffectsAndWarpKeepDistinctSupportRules` | 49.613 µs | 1.924 µs |

</details>

<details>
<summary>recipe.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/playground/benches/recipe.cpp) · [Tests](../../../apps/playground/tests/recipe.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MoveLastStage/128` | cpu | 2.153 µs | 59.725 ns | 2.153 µs | 59,443,532.1 |
| `MoveLastStage/2048` | cpu | 41.924 µs | 2.047 µs | 41.921 µs | 48,850,280.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Recipe.EditsKeepStableIdsAndOriginalRevision` | 22.973 µs | 280.000 ns |
| `Recipe.RejectAmbiguousOrUnboundedEdits` | 23.324 µs | 360.000 ns |

</details>

<details>
<summary>run.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../apps/playground/benches/run.cpp) · [Tests](../../../apps/playground/tests/run.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ThresholdImage/512` | cpu | 19.225 µs | 581.538 ns | 19.224 µs | 13,635,387,093.8 |
| `ThresholdImage/2048` | cpu | 888.605 µs | 98.825 µs | 888.543 µs | 4,720,101,872.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Run.InspectCropThresholdAndTerminalNormalization` | 47.469 µs | 310.000 ns |
| `Run.TerminalCropReleasesTheLargeSlotBeforeWriting` | 595.334 µs | 3.536 µs |
| `Run.IdentitySkipsRowPaddingAndHonorsCancellation` | 17.904 µs | 591.000 ns |
| `Run.PreservePaddingAndMapPerspectivePixelCenters` | 48.402 µs | 5.270 µs |
| `Run.ConstantColorAndZeroEdgesThroughPhotometricChain` | 136.748 µs | 25.117 µs |

</details>

<details>
<summary>spatial.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/playground/benches/spatial.cpp) · [Tests](../../../apps/playground/tests/spatial.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `TransformPointSweep/65536` | cpu | 1.438 ms | 26.984 µs | 1.438 ms | 45,564,661.1 |
| `TransformPointSweep/1048576` | cpu | 22.602 ms | 385.856 µs | 22.602 ms | 46,393,635.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Spatial.ClipDisplayInTargetFrameAndRetainPhysicalLabel` | 26.640 µs | 702.000 ns |
| `Spatial.RecoverAllOriginalIdsFromOneVoxel` | 21.741 µs | 130.000 ns |

</details>

## Earlier measurements
<!-- current:end -->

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
