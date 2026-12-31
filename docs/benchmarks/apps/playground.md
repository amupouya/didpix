# playground · workflows

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**12 file pairs · 24 kernel cases · 32 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>align.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/playground/benches/align.cpp) · [Tests](../../../apps/playground/tests/align.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ProjectLidarSweep/65536` | cpu | 2.840 ms | 47.844 µs | 2.840 ms | 23,080,116.5 |
| `ProjectLidarSweep/1048576` | cpu | 64.475 ms | 146.695 µs | 64.490 ms | 16,263,421.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Align.CameraHistoryAndMissingProjectionEvidence` | 121.810 µs | 160.000 ns |
| `Align.DepthHolesAndOriginalPixels` | 52.639 µs | 11.161 µs |

</details>

<details>
<summary>batch.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/playground/benches/batch.cpp) · [Tests](../../../apps/playground/tests/batch.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CropBatch/256` | cpu | 1.258 ms | 51.428 µs | 1.257 ms | 203,571.5 |
| `CropBatch/4096` | cpu | 20.970 ms | 1.970 ms | 20.971 ms | 195,322.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Batch.MixedInputsRetainOrderAndFailureEvidence` | 114.235 µs | 7.864 µs |
| `Batch.RespectLimitsStopAndCallbackFailures` | 55.925 µs | 792.000 ns |

</details>

<details>
<summary>diff.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/playground/benches/diff.cpp) · [Tests](../../../apps/playground/tests/diff.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CompareROI/32` | cpu | 5.063 µs | 192.961 ns | 5.166 µs | 202,235,434.8 |
| `CompareROI/256` | cpu | 119.683 µs | 6.164 µs | 119.679 µs | 547,578,659.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Diff.LocalEqualizationDiffersFromFullReplay` | 138.171 µs | 6.341 µs |
| `Diff.PlanarChannelsAndBoundedOutput` | 77.036 µs | 200.000 ns |
| `Diff.MultiStageHaloAndStridedFloatPixels` | 123.193 µs | 9.748 µs |
| `Diff.SixteenBitPreviewPreservesLowBitsAndTheFullUnsignedRange` | 87.545 µs | 1.914 µs |

</details>

<details>
<summary>export.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/playground/benches/export.cpp) · [Tests](../../../apps/playground/tests/export.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ExportOpenCvChain/128` | cpu | 72.568 µs | 4.579 µs | 72.562 µs | 1,763,863.9 |
| `ExportOpenCvChain/2048` | cpu | 1.184 ms | 18.949 µs | 1.184 ms | 1,729,475.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Export.PreserveChannelsOrderAndParameters` | 86.012 µs | 17.423 µs |
| `Export.ReportAllBlockersAndNeverEmitPartialCode` | 29.616 µs | 5.731 µs |
| `Export.PhotometricAndBinaryEffectsKeepTheirOrderAndExactParameters` | 127.261 µs | 8.998 µs |

</details>

<details>
<summary>labels.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/playground/benches/labels.cpp) · [Tests](../../../apps/playground/tests/labels.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ClipBoxLabels/4096` | cpu | 982.990 µs | 44.013 µs | 982.973 µs | 4,166,879.1 |
| `ClipBoxLabels/65536` | cpu | 17.137 ms | 739.730 µs | 17.137 ms | 3,824,323.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Labels.CroppedObjectsStayLostAfterPadding` | 102.112 µs | 16.451 µs |
| `Labels.RefuseStaleAttachmentsEvenOnIdentity` | 34.636 µs | 3.106 µs |
| `Labels.CancelBeforeCopyingUnchangedShapes` | 22.683 µs | 4.228 µs |

</details>

<details>
<summary>output.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/playground/benches/output.cpp) · [Tests](../../../apps/playground/tests/output.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RenderFromOriginal/512` | cpu | 236.796 µs | 28.485 µs | 240.980 µs | 1,107,044,004.7 |
| `RenderFromOriginal/2048` | cpu | 7.534 ms | 1.496 ms | 7.534 ms | 556,701,104.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Output.ReplayFullOriginalAfterApproximatePreview` | 90.741 µs | 8.737 µs |
| `Output.RejectRewrappedFullPreviewAndChangedInputBehindResize` | 78.238 µs | 4.678 µs |

</details>

<details>
<summary>plan.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/playground/benches/plan.cpp) · [Tests](../../../apps/playground/tests/plan.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `PlanFilterChain/128` | cpu | 3.385 µs | 58.388 ns | 3.384 µs | 37,815,725.3 |
| `PlanFilterChain/2048` | cpu | 55.005 µs | 1.662 µs | 55.000 µs | 37,233,002.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Plan.ResolveDisabledStepsAndWorkspace` | 64.812 µs | 15.409 µs |
| `Plan.ValidateDependenciesBeforeProcessing` | 84.219 µs | 22.533 µs |

</details>

<details>
<summary>preset.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/playground/benches/preset.cpp) · [Tests](../../../apps/playground/tests/preset.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReadBlurPreset/128` | cpu | 11.259 µs | 224.742 ns | 11.257 µs | 11,368,960.7 |
| `ReadBlurPreset/2048` | cpu | 193.130 µs | 1.161 µs | 193.114 µs | 10,604,262.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Preset.ParseIndependentExampleAndPreserveSettings` | 74.040 µs | 27.061 µs |
| `Preset.RejectUnknownAndTruncatedInputs` | 77.496 µs | 2.535 µs |
| `Preset.PreservePerspectiveAndLookupTables` | 331.135 µs | 73.228 µs |
| `Preset.GeometryAndEffectsRetainExplicitWireSettings` | 244.000 µs | 62.337 µs |

</details>

<details>
<summary>preview.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/playground/benches/preview.cpp) · [Tests](../../../apps/playground/tests/preview.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RenderLocalBlur/512` | cpu | 40.954 µs | 357.124 ns | 40.952 µs | 1,600,241,321.7 |
| `RenderLocalBlur/2048` | cpu | 716.698 µs | 25.959 µs | 716.678 µs | 1,463,064,910.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Preview.LocalHaloIncludesNeighborAndFitsTileBudget` | 59.342 µs | 13.436 µs |
| `Preview.GlobalEffectsAndWarpKeepDistinctSupportRules` | 105.930 µs | 4.318 µs |

</details>

<details>
<summary>recipe.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/playground/benches/recipe.cpp) · [Tests](../../../apps/playground/tests/recipe.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MoveLastStage/128` | cpu | 2.026 µs | 159.028 ns | 2.028 µs | 63,174,211.7 |
| `MoveLastStage/2048` | cpu | 38.567 µs | 2.242 µs | 38.605 µs | 53,102,428.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Recipe.EditsKeepStableIdsAndOriginalRevision` | 38.513 µs | 6.453 µs |
| `Recipe.RejectAmbiguousOrUnboundedEdits` | 37.470 µs | 8.074 µs |

</details>

<details>
<summary>run.cpp · 2 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/playground/benches/run.cpp) · [Tests](../../../apps/playground/tests/run.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ThresholdImage/512` | cpu | 18.835 µs | 1.025 µs | 18.831 µs | 13,918,281,954.6 |
| `ThresholdImage/2048` | cpu | 847.093 µs | 55.803 µs | 847.007 µs | 4,951,408,805.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Run.InspectCropThresholdAndTerminalNormalization` | 91.152 µs | 18.184 µs |
| `Run.IdentitySkipsRowPaddingAndHonorsCancellation` | 30.087 µs | 9.217 µs |
| `Run.PreservePaddingAndMapPerspectivePixelCenters` | 80.692 µs | 7.414 µs |
| `Run.ConstantColorAndZeroEdgesThroughPhotometricChain` | 221.768 µs | 1.594 µs |

</details>

<details>
<summary>spatial.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/playground/benches/spatial.cpp) · [Tests](../../../apps/playground/tests/spatial.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `TransformPointSweep/65536` | cpu | 1.389 ms | 80.895 µs | 1.389 ms | 47,190,714.9 |
| `TransformPointSweep/1048576` | cpu | 22.053 ms | 1.397 ms | 22.053 ms | 47,548,364.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Spatial.ClipDisplayInTargetFrameAndRetainPhysicalLabel` | 47.760 µs | 1.172 µs |
| `Spatial.RecoverAllOriginalIdsFromOneVoxel` | 41.058 µs | 1.011 µs |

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
