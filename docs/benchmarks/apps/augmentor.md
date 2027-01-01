# augmentor · workflows

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**12 file pairs · 26 kernel cases · 31 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>batch.cpp · 4 kernels · 4 scenarios</summary>

[Benchmark](../../../apps/augmentor/benches/batch.cpp) · [Tests](../../../apps/augmentor/tests/batch.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `CollectSeededCrops/256` | cpu | 5.294 ms | 280.641 µs | 5.294 ms | 48,357.0 |
| `CollectSeededCrops/1024` | cpu | 23.430 ms | 1.776 ms | 23.430 ms | 43,705.5 |
| `StreamSeededCrops/256` | cpu | 2.974 ms | 156.389 µs | 2.974 ms | 86,066.4 |
| `StreamSeededCrops/4096` | cpu | 47.253 ms | 2.425 ms | 47.253 ms | 86,683.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Batch.StreamCartesianProductWithReproducibleEvidence` | 293.424 µs | 19.517 µs |
| `Batch.StopBetweenVariationsAndPropagateSinkFailure` | 52.629 µs | 291.000 ns |
| `Batch.CollectOwnsPaddedOriginalsAndBoundsTheWholePage` | 83.037 µs | 320.000 ns |
| `Batch.CollectWritesTheLastCropDirectlyAndKeepsEachMapping` | 126.649 µs | 200.000 ns |

</details>

<details>
<summary>dropout.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/augmentor/benches/dropout.cpp) · [Tests](../../../apps/augmentor/tests/dropout.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SubsampleSweep/16384` | cpu | 980.978 µs | 78.362 µs | 980.969 µs | 16,701,703.7 |
| `SubsampleSweep/262144` | cpu | 33.307 ms | 2.812 ms | 33.320 ms | 7,870,640.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Dropout.SeparateMissingAndDeliberatelyRemovedSensors` | 92.765 µs | 1.763 µs |
| `Dropout.PreserveSparseIdentitiesAndSelectionVisibility` | 88.247 µs | 592.000 ns |
| `Dropout.PreventCrossSceneReplayWithSameNumericSensorId` | 42.390 µs | 60.000 ns |

</details>

<details>
<summary>export.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/augmentor/benches/export.cpp) · [Tests](../../../apps/augmentor/tests/export.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ExportChosenWindows/1024` | cpu | 800.700 µs | 18.126 µs | 800.656 µs | 1,278,880.5 |
| `ExportChosenWindows/16384` | cpu | 15.900 ms | 1.569 ms | 15.901 ms | 1,030,425.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Export.ExportActualChoicesAndExcludeSkippedSteps` | 84.279 µs | 5.190 µs |
| `Export.NeverSupplyPartialPrograms` | 40.176 µs | 1.182 µs |

</details>

<details>
<summary>image.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/augmentor/benches/image.cpp) · [Tests](../../../apps/augmentor/tests/image.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReflectPixels/512` | cpu | 77.151 µs | 14.023 µs | 77.143 µs | 3,397,815,413.6 |
| `ReflectPixels/2048` | cpu | 2.179 ms | 155.609 µs | 2.180 ms | 1,924,448,392.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Image.WarpAndPhotometryUseOriginalPixelsEveryTime` | 145.384 µs | 1.192 µs |
| `Image.IdentityBorrowsAndRejectsChangedRevision` | 34.225 µs | 50.000 ns |

</details>

<details>
<summary>labels.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/augmentor/benches/labels.cpp) · [Tests](../../../apps/augmentor/tests/labels.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MeasureCropVisibility/1024` | cpu | 301.371 µs | 21.272 µs | 301.369 µs | 3,397,809.9 |
| `MeasureCropVisibility/16384` | cpu | 5.261 ms | 330.294 µs | 5.269 ms | 3,113,987.3 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Labels.RetainLostSourcesAndDisconnectedFragmentsAcrossWarps` | 125.868 µs | 10.751 µs |
| `Labels.PreservePartialBoxAndRejectStaleInput` | 21.982 µs | 281.000 ns |
| `Labels.NoWarpMeasuresRotatedPolygonAndSparseMaskWithoutLosingIdentity` | 68.459 µs | 1.482 µs |

</details>

<details>
<summary>policy.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/augmentor/benches/policy.cpp) · [Tests](../../../apps/augmentor/tests/policy.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReassessVisibility/1024` | cpu | 61.135 µs | 3.484 µs | 61.133 µs | 16,749,834.2 |
| `ReassessVisibility/16384` | cpu | 2.428 ms | 200.098 µs | 2.428 ms | 6,748,620.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Policy.FourMissingObjectsAndTwoRecoveriesWithoutResampling` | 172.927 µs | 1.443 µs |
| `Policy.MissingEvidenceAndStaleSchema` | 26.250 µs | 51.000 ns |
| `Policy.StrongerLaterActionWinsAndCannotBeUndoneByARecovery` | 22.963 µs | 110.000 ns |

</details>

<details>
<summary>recipe.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/augmentor/benches/recipe.cpp) · [Tests](../../../apps/augmentor/tests/recipe.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ValidateDistributions/256` | cpu | 17.748 µs | 2.154 µs | 17.747 µs | 14,423,755.3 |
| `ValidateDistributions/4096` | cpu | 441.494 µs | 39.543 µs | 441.456 µs | 9,277,587.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Recipe.PreserveOrderAndValidateEveryAlternative` | 33.623 µs | 312.000 ns |
| `Recipe.RejectImpossibleInputsBeforeDrawing` | 28.194 µs | 61.000 ns |

</details>

<details>
<summary>replay.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/augmentor/benches/replay.cpp) · [Tests](../../../apps/augmentor/tests/replay.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RebuildChosenCrops/1024` | cpu | 117.185 µs | 13.058 µs | 117.186 µs | 8,738,296.8 |
| `RebuildChosenCrops/16384` | cpu | 5.431 ms | 402.232 µs | 5.431 ms | 3,016,592.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Replay.ReuseRecordedWindowAndThreshold` | 95.781 µs | 371.000 ns |
| `Replay.RejectStaleDataAndExcludeSkippedSteps` | 24.547 µs | 151.000 ns |
| `Replay.ReopenConcreteHostChoicesWithoutRedrawing` | 108.284 µs | 741.000 ns |

</details>

<details>
<summary>report.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/augmentor/benches/report.cpp) · [Tests](../../../apps/augmentor/tests/report.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `AggregateSurvival/1024` | cpu | 286.098 µs | 15.034 µs | 286.070 µs | 3,579,193.0 |
| `AggregateSurvival/16384` | cpu | 5.755 ms | 378.652 µs | 5.755 ms | 2,846,737.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Report.RareClassAndFirstLossDenominatorsAcrossSeeds` | 49.173 µs | 3.937 µs |
| `Report.CountMultipleShapesOnceAndRefuseMixedPolicies` | 24.567 µs | 211.000 ns |
| `Report.CountStageExitsWithoutReenteringRemovedObjects` | 713.998 µs | 35.567 µs |

</details>

<details>
<summary>sample.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/augmentor/benches/sample.cpp) · [Tests](../../../apps/augmentor/tests/sample.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SampleStages/4` | cpu | 33.881 µs | 2.122 µs | 33.875 µs | 118,059.7 |
| `SampleStages/64` | cpu | 556.286 µs | 67.050 µs | 556.282 µs | 115,048.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Sample.SkippedResizeAndZeroWeightsCannotAffectCrop` | 89.389 µs | 440.000 ns |
| `Sample.SharedSubjectsAndIndependentVariations` | 252.055 µs | 1.893 µs |

</details>

<details>
<summary>spatial.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/augmentor/benches/spatial.cpp) · [Tests](../../../apps/augmentor/tests/spatial.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `ReframePointCloud/65536` | cpu | 1.216 ms | 28.977 µs | 1.216 ms | 53,909,935.5 |
| `ReframePointCloud/1048576` | cpu | 33.384 ms | 2.725 ms | 33.384 ms | 31,409,705.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Spatial.ReframeAllTargetsAndRetainProjectedPixelAfterCrop` | 80.953 µs | 5.330 µs |
| `Spatial.FixedFramePerturbationAndInvalidMotions` | 107.693 µs | 1.893 µs |

</details>

<details>
<summary>synthetic.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/augmentor/benches/synthetic.cpp) · [Tests](../../../apps/augmentor/tests/synthetic.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `GenerateBoundaryMarkers/512` | cpu | 4.686 ms | 119.531 µs | 4.687 ms | 55,939,368.3 |
| `GenerateBoundaryMarkers/2048` | cpu | 72.297 ms | 936.390 µs | 72.313 ms | 58,015,024.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Synthetic.FourKnownBoundaryMarkersAndHoldoutProtection` | 16.431 µs | 30.000 ns |
| `Synthetic.OpaquePatchTracksFullPartialAndUnaffectedTargets` | 26.040 µs | 440.000 ns |

</details>

## Earlier measurements
<!-- current:end -->

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/workflows.md) · [Component](../../../apps/augmentor)

**12 file pairs · 24 Release cases · 29 Debug scenarios**

Parameter sampling, replay, label survival and generation. Sampling and application are timed separately.

## Measurements

[batch](#batch) · [dropout](#dropout) · [export](#export) · [image](#image) · [labels](#labels) · [policy](#policy) · [recipe](#recipe) · [replay](#replay) · [report](#report) · [sample](#sample) · [spatial](#spatial) · [synthetic](#synthetic)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### batch

[Benchmark](../../../apps/augmentor/benches/batch.cpp) · [Correctness tests](../../../apps/augmentor/tests/batch.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `StreamSeededCrops/256` | CPU | 2.833 ms | 43.18 µs | 2.835 ms | 90,376 |
| `StreamSeededCrops/4096` | CPU | 45.581 ms | 614.33 µs | 45.582 ms | 89,862 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Batch.StreamCartesianProductWithReproducibleEvidence` | 372.13 µs | 16.23 µs |
| `Batch.StopBetweenVariationsAndPropagateSinkFailure` | 57.03 µs | 4.96 µs |

</details>

### dropout

[Benchmark](../../../apps/augmentor/benches/dropout.cpp) · [Correctness tests](../../../apps/augmentor/tests/dropout.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SubsampleSweep/16384` | CPU | 1.891 ms | 42.33 µs | 1.891 ms | 8,664,485 |
| `SubsampleSweep/262144` | CPU | 32.914 ms | 768.94 µs | 32.915 ms | 7,964,466 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Dropout.SeparateMissingAndDeliberatelyRemovedSensors` | 125.25 µs | 4.50 µs |
| `Dropout.PreserveSparseIdentitiesAndSelectionVisibility` | 107.20 µs | 7.57 µs |
| `Dropout.PreventCrossSceneReplayWithSameNumericSensorId` | 47.32 µs | 3.77 µs |

</details>

### export

[Benchmark](../../../apps/augmentor/benches/export.cpp) · [Correctness tests](../../../apps/augmentor/tests/export.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ExportChosenWindows/1024` | CPU | 764.15 µs | 27.81 µs | 764.16 µs | 1,340,053 |
| `ExportChosenWindows/16384` | CPU | 12.858 ms | 662.96 µs | 12.858 ms | 1,274,230 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Export.ExportActualChoicesAndExcludeSkippedSteps` | 115.90 µs | 10.45 µs |
| `Export.NeverSupplyPartialPrograms` | 48.21 µs | 701.0 ns |

</details>

### image

[Benchmark](../../../apps/augmentor/benches/image.cpp) · [Correctness tests](../../../apps/augmentor/tests/image.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReflectPixels/512` | CPU | 67.29 µs | 3.35 µs | 67.28 µs | 3,895,663,082 |
| `ReflectPixels/2048` | CPU | 2.200 ms | 48.79 µs | 2.200 ms | 1,906,487,953 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Image.WarpAndPhotometryUseOriginalPixelsEveryTime` | 184.52 µs | 882.0 ns |
| `Image.IdentityBorrowsAndRejectsChangedRevision` | 20.45 µs | 1.55 µs |

</details>

### labels

[Benchmark](../../../apps/augmentor/benches/labels.cpp) · [Correctness tests](../../../apps/augmentor/tests/labels.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MeasureCropVisibility/1024` | CPU | 251.67 µs | 27.23 µs | 251.64 µs | 4,068,822 |
| `MeasureCropVisibility/16384` | CPU | 5.060 ms | 407.22 µs | 5.060 ms | 3,237,913 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Labels.RetainLostSourcesAndDisconnectedFragmentsAcrossWarps` | 172.00 µs | 36.20 µs |
| `Labels.PreservePartialBoxAndRejectStaleInput` | 25.23 µs | 1.65 µs |
| `Labels.NoWarpMeasuresRotatedPolygonAndSparseMaskWithoutLosingIdentity` | 89.86 µs | 2.79 µs |

</details>

### policy

[Benchmark](../../../apps/augmentor/benches/policy.cpp) · [Correctness tests](../../../apps/augmentor/tests/policy.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReassessVisibility/1024` | CPU | 58.54 µs | 4.10 µs | 58.54 µs | 17,491,028 |
| `ReassessVisibility/16384` | CPU | 1.952 ms | 86.58 µs | 1.952 ms | 8,395,062 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Policy.FourMissingObjectsAndTwoRecoveriesWithoutResampling` | 220.89 µs | 10.99 µs |
| `Policy.MissingEvidenceAndStaleSchema` | 30.33 µs | 1.05 µs |
| `Policy.StrongerLaterActionWinsAndCannotBeUndoneByARecovery` | 26.67 µs | 241.0 ns |

</details>

### recipe

[Benchmark](../../../apps/augmentor/benches/recipe.cpp) · [Correctness tests](../../../apps/augmentor/tests/recipe.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ValidateDistributions/256` | CPU | 13.98 µs | 554.8 ns | 13.98 µs | 18,308,958 |
| `ValidateDistributions/4096` | CPU | 334.00 µs | 18.60 µs | 333.76 µs | 12,263,568 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Recipe.PreserveOrderAndValidateEveryAlternative` | 40.82 µs | 5.16 µs |
| `Recipe.RejectImpossibleInputsBeforeDrawing` | 35.33 µs | 2.59 µs |

</details>

### replay

[Benchmark](../../../apps/augmentor/benches/replay.cpp) · [Correctness tests](../../../apps/augmentor/tests/replay.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RebuildChosenCrops/1024` | CPU | 96.10 µs | 6.36 µs | 96.10 µs | 10,655,915 |
| `RebuildChosenCrops/16384` | CPU | 5.392 ms | 257.20 µs | 5.392 ms | 3,038,730 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Replay.ReuseRecordedWindowAndThreshold` | 124.31 µs | 1.25 µs |
| `Replay.RejectStaleDataAndExcludeSkippedSteps` | 31.44 µs | 1.19 µs |
| `Replay.ReopenConcreteHostChoicesWithoutRedrawing` | 130.77 µs | 391.0 ns |

</details>

### report

[Benchmark](../../../apps/augmentor/benches/report.cpp) · [Correctness tests](../../../apps/augmentor/tests/report.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `AggregateSurvival/1024` | CPU | 280.01 µs | 11.52 µs | 279.99 µs | 3,657,022 |
| `AggregateSurvival/16384` | CPU | 5.417 ms | 116.69 µs | 5.417 ms | 3,024,285 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Report.RareClassAndFirstLossDenominatorsAcrossSeeds` | 71.53 µs | 90.0 ns |
| `Report.CountMultipleShapesOnceAndRefuseMixedPolicies` | 30.68 µs | 1.30 µs |
| `Report.CountStageExitsWithoutReenteringRemovedObjects` | 914.01 µs | 22.15 µs |

</details>

### sample

[Benchmark](../../../apps/augmentor/benches/sample.cpp) · [Correctness tests](../../../apps/augmentor/tests/sample.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SampleStages/4` | CPU | 29.08 µs | 491.1 ns | 29.07 µs | 137,574 |
| `SampleStages/64` | CPU | 472.10 µs | 12.44 µs | 472.41 µs | 135,565 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Sample.SkippedResizeAndZeroWeightsCannotAffectCrop` | 101.39 µs | 9.46 µs |
| `Sample.SharedSubjectsAndIndependentVariations` | 296.30 µs | 9.30 µs |

</details>

### spatial

[Benchmark](../../../apps/augmentor/benches/spatial.cpp) · [Correctness tests](../../../apps/augmentor/tests/spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReframePointCloud/65536` | CPU | 1.127 ms | 110.95 µs | 1.127 ms | 58,158,444 |
| `ReframePointCloud/1048576` | CPU | 31.559 ms | 2.133 ms | 31.559 ms | 33,225,935 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Spatial.ReframeAllTargetsAndRetainProjectedPixelAfterCrop` | 89.20 µs | 2.00 µs |
| `Spatial.FixedFramePerturbationAndInvalidMotions` | 115.45 µs | 1.98 µs |

</details>

### synthetic

[Benchmark](../../../apps/augmentor/benches/synthetic.cpp) · [Correctness tests](../../../apps/augmentor/tests/synthetic.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `GenerateBoundaryMarkers/512` | CPU | 4.507 ms | 75.26 µs | 4.507 ms | 58,164,449 |
| `GenerateBoundaryMarkers/2048` | CPU | 71.607 ms | 547.31 µs | 71.607 ms | 58,574,142 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Synthetic.FourKnownBoundaryMarkersAndHoldoutProtection` | 20.34 µs | 4.11 µs |
| `Synthetic.OpaquePatchTracksFullPartialAndUnaffectedTargets` | 38.54 µs | 3.63 µs |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)
