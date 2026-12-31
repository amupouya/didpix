# probe · workflows

<!-- current:start -->
[Current suite](../README.md#current-suite) · [Measurement method](../README.md#current-method)

## Current run

**12 file pairs · 24 kernel cases · 31 scenarios**. Open a file to see its results. CUDA marks cases taken from the GPU-enabled build.

<details>
<summary>affine.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/probe/benches/affine.cpp) · [Tests](../../../apps/probe/tests/affine.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `EstimateChannelScaling/65536` | cpu | 1.344 ms | 79.888 µs | 1.362 ms | 48,767,538.1 |
| `EstimateChannelScaling/1048576` | cpu | 21.352 ms | 2.510 ms | 21.415 ms | 49,109,397.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Affine.IdentifyReverseChannelsAndOutputPadding` | 17.183 µs | 391.000 ns |
| `Affine.FlatEvidenceIsInsufficient` | 12.022 µs | 301.000 ns |
| `Affine.NegativeStrideAndNonfiniteSample` | 13.655 µs | 111.000 ns |

</details>

<details>
<summary>capture.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/probe/benches/capture.cpp) · [Tests](../../../apps/probe/tests/capture.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `InspectNpyInput/65536` | cpu | 821.068 µs | 16.281 µs | 837.479 µs | 79,818,041.8 |
| `InspectNpyInput/1048576` | cpu | 14.139 ms | 386.437 µs | 14.139 ms | 74,163,689.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Capture.NumericNpyAndWrongCapturePoint` | 38.202 µs | 1.332 µs |
| `Capture.KnownPerChannelQuantization` | 27.833 µs | 421.000 ns |

</details>

<details>
<summary>check.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/probe/benches/check.cpp) · [Tests](../../../apps/probe/tests/check.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `VerifyHeldInput/65536` | cpu | 1.393 ms | 42.336 µs | 1.393 ms | 47,046,448.0 |
| `VerifyHeldInput/1048576` | cpu | 22.029 ms | 842.706 µs | 22.224 ms | 47,598,856.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Check.FailDoubleScaleOnHeldInput` | 509.912 µs | 13.055 µs |
| `Check.RejectUnrelatedSourceStaleProfileAndPredictionOnly` | 478.844 µs | 11.242 µs |

</details>

<details>
<summary>diff.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/probe/benches/diff.cpp) · [Tests](../../../apps/probe/tests/diff.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DiffProbe/1024` | cpu | 20.614 µs | 1.460 µs | 20.799 µs | 49,675,587.4 |
| `DiffProbe/65536` | cpu | 1.414 ms | 183.421 µs | 1.415 ms | 46,346,935.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Diff.ExtraScaleIsSupportedOnlyByVaryingSignals` | 19.607 µs | 291.000 ns |
| `Diff.EqualPixelsInDifferentOrders` | 17.944 µs | 231.000 ns |
| `Diff.MixedNumericRepresentationsPreserveTheSameMismatch` | 1.329 ms | 65.894 µs |

</details>

<details>
<summary>export.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/probe/benches/export.cpp) · [Tests](../../../apps/probe/tests/export.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `GenerateOpenCvRecipes/1024` | cpu | 6.178 ms | 482.343 µs | 6.178 ms | 165,743.3 |
| `GenerateOpenCvRecipes/16384` | cpu | 87.055 ms | 3.678 ms | 87.383 ms | 188,202.8 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Export.GuardAmbiguityAndUnsupportedInputs` | 36.619 µs | 91.000 ns |
| `Export.FixedNearestCropEmitsBothBackends` | 49.624 µs | 210.000 ns |

</details>

<details>
<summary>geometry.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/probe/benches/geometry.cpp) · [Tests](../../../apps/probe/tests/geometry.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RenderLetterbox/512` | cpu | 177.594 µs | 5.805 µs | 177.716 µs | 1,476,086,914.7 |
| `RenderLetterbox/2048` | cpu | 4.373 ms | 282.503 µs | 4.373 ms | 959,159,878.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Geometry.OddPaddingAndCentralCropUseActualRoundedExtents` | 18.455 µs | 41.000 ns |
| `Geometry.RenderActualCropAndLimitWorkspace` | 32.852 µs | 0.000 ns |

</details>

<details>
<summary>infer.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../apps/probe/benches/infer.cpp) · [Tests](../../../apps/probe/tests/infer.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RecoverPreprocessing/224` | cpu | 3.735 ms | 59.014 µs | 3.787 ms | 13,435,384.0 |
| `RecoverPreprocessing/640` | cpu | 32.802 ms | 1.618 ms | 33.134 ms | 12,486,944.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Infer.DistinguishSixSpatialAndChannelCombinations` | 8.636 ms | 51.187 µs |
| `Infer.GrayRequestsColorAndSquareResizeNeedsDifferentAspect` | 390.267 µs | 4.188 µs |
| `Infer.OutOfFamilyEvidenceDoesNotForceBestGuess` | 609.831 µs | 24.597 µs |
| `Infer.UnscaledViewsKeepEveryEquivalentHypothesisWithoutScratch` | 181.252 µs | 4.618 µs |
| `Infer.SinglePlaneAndMissingColorInformation` | 23.274 µs | 731.000 ns |

</details>

<details>
<summary>layout.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/probe/benches/layout.cpp) · [Tests](../../../apps/probe/tests/layout.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SelectBatchImages/4096` | cpu | 1.377 ms | 35.205 µs | 1.387 ms | 2,973,775.5 |
| `SelectBatchImages/65536` | cpu | 23.387 ms | 1.202 ms | 23.633 ms | 2,802,213.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Layout.TwoCompatibleOrdersStayAmbiguous` | 17.102 µs | 60.000 ns |
| `Layout.SelectSecondNchwSampleWithoutPacking` | 12.073 µs | 201.000 ns |

</details>

<details>
<summary>profile.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/probe/benches/profile.cpp) · [Tests](../../../apps/probe/tests/profile.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RestoreCalibrationProfile/65536` | cpu | 1.987 ms | 50.731 µs | 2.017 ms | 32,990,110.0 |
| `RestoreCalibrationProfile/1048576` | cpu | 30.626 ms | 804.114 µs | 31.270 ms | 34,238,650.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Profile.ArchivePinsSourceReferenceAndTolerance` | 669.383 µs | 25.177 µs |
| `Profile.BfloatBitsAndNonfiniteBaseline` | 483.983 µs | 25.517 µs |
| `Profile.UnknownArchiveRevisionIsRejected` | 526.483 µs | 36.038 µs |

</details>

<details>
<summary>report.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/probe/benches/report.cpp) · [Tests](../../../apps/probe/tests/report.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DiagnoseAmbiguousChannels/224` | cpu | 2.635 ms | 17.137 µs | 2.664 ms | 19,045,366.9 |
| `DiagnoseAmbiguousChannels/640` | cpu | 23.166 ms | 923.846 µs | 23.517 ms | 17,681,129.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Report.AmbiguousSignalsDoNotPublishAUniqueEstimate` | 126.489 µs | 2.895 µs |
| `Report.UnknownOutputAndMissingCheckAreExplicit` | 82.656 µs | 2.925 µs |

</details>

<details>
<summary>spatial.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/probe/benches/spatial.cpp) · [Tests](../../../apps/probe/tests/spatial.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `InferDepthUnits/65536` | cpu | 321.972 µs | 53.640 µs | 326.536 µs | 203,545,725.8 |
| `InferDepthUnits/1048576` | cpu | 5.799 ms | 396.923 µs | 5.889 ms | 180,815,381.2 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Spatial.DepthAndHalfPixelEvidence` | 16.942 µs | 1.362 µs |
| `Spatial.VoxelAxesAndIndexBase` | 16.031 µs | 39.000 ns |
| `Spatial.PointAliasesRemainVisible` | 43.553 µs | 5.399 µs |

</details>

<details>
<summary>target.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/probe/benches/target.cpp) · [Tests](../../../apps/probe/tests/target.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MakeCalibrationImage/512` | cpu | 4.539 ms | 30.404 µs | 4.588 ms | 57,758,847.1 |
| `MakeCalibrationImage/2048` | cpu | 75.405 ms | 2.542 ms | 76.482 ms | 55,623,735.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Target.KnownSignals` | 35.958 µs | 962.000 ns |
| `Target.RejectSmallAndOversizedTargets` | 15.570 µs | 302.000 ns |

</details>

## Earlier measurements
<!-- current:end -->

[All reports](../README.md) · [Method](../README.md#method) · [Tutorial](../../tutor/workflows.md) · [Component](../../../apps/probe)

**12 file pairs · 24 Release cases · 31 Debug scenarios**

Calibration targets, tensor layout and preprocessing hypotheses. The measurements operate on probes and captures supplied to the library.

## Measurements

[affine](#affine) · [capture](#capture) · [check](#check) · [diff](#diff) · [export](#export) · [geometry](#geometry) · [infer](#infer) · [layout](#layout) · [profile](#profile) · [report](#report) · [spatial](#spatial) · [target](#target)

Median and MAD use the indicated clock. Wall is the median elapsed time.
Units/s counts the work units defined in each source. Open a scenario table
for full test times including fixtures and assertions.

### affine

[Benchmark](../../../apps/probe/benches/affine.cpp) · [Correctness tests](../../../apps/probe/tests/affine.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `EstimateChannelScaling/65536` | CPU | 1.226 ms | 38.10 µs | 1.228 ms | 53,470,438 |
| `EstimateChannelScaling/1048576` | CPU | 20.562 ms | 759.78 µs | 20.563 ms | 50,995,503 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Affine.IdentifyReverseChannelsAndOutputPadding` | 24.43 µs | 301.0 ns |
| `Affine.FlatEvidenceIsInsufficient` | 14.39 µs | 1.03 µs |
| `Affine.NegativeStrideAndNonfiniteSample` | 15.00 µs | 230.0 ns |

</details>

### capture

[Benchmark](../../../apps/probe/benches/capture.cpp) · [Correctness tests](../../../apps/probe/tests/capture.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `InspectNpyInput/65536` | CPU | 849.37 µs | 11.90 µs | 849.35 µs | 77,158,321 |
| `InspectNpyInput/1048576` | CPU | 14.155 ms | 159.25 µs | 14.155 ms | 74,076,868 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Capture.NumericNpyAndWrongCapturePoint` | 57.97 µs | 9.61 µs |
| `Capture.KnownPerChannelQuantization` | 45.27 µs | 7.43 µs |

</details>

### check

[Benchmark](../../../apps/probe/benches/check.cpp) · [Correctness tests](../../../apps/probe/tests/check.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `VerifyHeldInput/65536` | CPU | 1.424 ms | 75.83 µs | 1.424 ms | 46,036,683 |
| `VerifyHeldInput/1048576` | CPU | 24.159 ms | 1.480 ms | 24.583 ms | 43,403,863 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Check.FailDoubleScaleOnHeldInput` | 606.25 µs | 22.01 µs |
| `Check.RejectUnrelatedSourceStaleProfileAndPredictionOnly` | 588.85 µs | 29.48 µs |

</details>

### diff

[Benchmark](../../../apps/probe/benches/diff.cpp) · [Correctness tests](../../../apps/probe/tests/diff.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DiffProbe/1024` | CPU | 22.63 µs | 1.31 µs | 22.62 µs | 45,257,541 |
| `DiffProbe/65536` | CPU | 1.489 ms | 77.85 µs | 1.496 ms | 44,022,388 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Diff.ExtraScaleIsSupportedOnlyByVaryingSignals` | 22.58 µs | 3.52 µs |
| `Diff.EqualPixelsInDifferentOrders` | 20.04 µs | 30.0 ns |
| `Diff.MixedNumericRepresentationsPreserveTheSameMismatch` | 1.458 ms | 14.53 µs |

</details>

### export

[Benchmark](../../../apps/probe/benches/export.cpp) · [Correctness tests](../../../apps/probe/tests/export.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `GenerateOpenCvRecipes/1024` | CPU | 6.893 ms | 322.48 µs | 6.892 ms | 148,564 |
| `GenerateOpenCvRecipes/16384` | CPU | 101.278 ms | 8.886 ms | 101.282 ms | 161,773 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Export.GuardAmbiguityAndUnsupportedInputs` | 37.90 µs | 2.72 µs |
| `Export.FixedNearestCropEmitsBothBackends` | 52.90 µs | 1.78 µs |

</details>

### geometry

[Benchmark](../../../apps/probe/benches/geometry.cpp) · [Correctness tests](../../../apps/probe/tests/geometry.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RenderLetterbox/512` | CPU | 307.51 µs | 55.94 µs | 307.52 µs | 852,477,191 |
| `RenderLetterbox/2048` | CPU | 5.741 ms | 789.65 µs | 5.741 ms | 730,623,888 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Geometry.OddPaddingAndCentralCropUseActualRoundedExtents` | 26.60 µs | 712.0 ns |
| `Geometry.RenderActualCropAndLimitWorkspace` | 47.61 µs | 1.10 µs |

</details>

### infer

[Benchmark](../../../apps/probe/benches/infer.cpp) · [Correctness tests](../../../apps/probe/tests/infer.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RecoverPreprocessing/224` | CPU | 4.586 ms | 251.09 µs | 4.586 ms | 10,940,922 |
| `RecoverPreprocessing/640` | CPU | 37.730 ms | 1.529 ms | 37.729 ms | 10,856,223 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Infer.DistinguishSixSpatialAndChannelCombinations` | 10.075 ms | 182.50 µs |
| `Infer.GrayRequestsColorAndSquareResizeNeedsDifferentAspect` | 490.34 µs | 33.70 µs |
| `Infer.OutOfFamilyEvidenceDoesNotForceBestGuess` | 582.85 µs | 14.09 µs |
| `Infer.UnscaledViewsKeepEveryEquivalentHypothesisWithoutScratch` | 205.26 µs | 2.54 µs |
| `Infer.SinglePlaneAndMissingColorInformation` | 23.70 µs | 1.18 µs |

</details>

### layout

[Benchmark](../../../apps/probe/benches/layout.cpp) · [Correctness tests](../../../apps/probe/tests/layout.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SelectBatchImages/4096` | CPU | 1.605 ms | 71.16 µs | 1.605 ms | 2,551,441 |
| `SelectBatchImages/65536` | CPU | 26.051 ms | 2.566 ms | 26.052 ms | 2,515,675 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Layout.TwoCompatibleOrdersStayAmbiguous` | 25.00 µs | 1.72 µs |
| `Layout.SelectSecondNchwSampleWithoutPacking` | 16.08 µs | 451.0 ns |

</details>

### profile

[Benchmark](../../../apps/probe/benches/profile.cpp) · [Correctness tests](../../../apps/probe/tests/profile.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RestoreCalibrationProfile/65536` | CPU | 2.307 ms | 28.02 µs | 2.317 ms | 28,409,466 |
| `RestoreCalibrationProfile/1048576` | CPU | 35.045 ms | 2.614 ms | 35.045 ms | 29,920,746 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Profile.ArchivePinsSourceReferenceAndTolerance` | 908.13 µs | 69.05 µs |
| `Profile.BfloatBitsAndNonfiniteBaseline` | 666.99 µs | 33.48 µs |
| `Profile.UnknownArchiveRevisionIsRejected` | 828.18 µs | 98.35 µs |

</details>

### report

[Benchmark](../../../apps/probe/benches/report.cpp) · [Correctness tests](../../../apps/probe/tests/report.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DiagnoseAmbiguousChannels/224` | CPU | 3.104 ms | 215.16 µs | 3.108 ms | 16,163,485 |
| `DiagnoseAmbiguousChannels/640` | CPU | 23.262 ms | 1.139 ms | 23.271 ms | 17,608,228 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Report.AmbiguousSignalsDoNotPublishAUniqueEstimate` | 132.92 µs | 2.23 µs |
| `Report.UnknownOutputAndMissingCheckAreExplicit` | 80.81 µs | 1.07 µs |

</details>

### spatial

[Benchmark](../../../apps/probe/benches/spatial.cpp) · [Correctness tests](../../../apps/probe/tests/spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `InferDepthUnits/65536` | CPU | 248.75 µs | 19.51 µs | 248.71 µs | 263,456,307 |
| `InferDepthUnits/1048576` | CPU | 5.973 ms | 75.11 µs | 6.021 ms | 175,548,754 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Spatial.DepthAndHalfPixelEvidence` | 21.18 µs | 1.87 µs |
| `Spatial.VoxelAxesAndIndexBase` | 17.09 µs | 771.0 ns |
| `Spatial.PointAliasesRemainVisible` | 48.23 µs | 821.0 ns |

</details>

### target

[Benchmark](../../../apps/probe/benches/target.cpp) · [Correctness tests](../../../apps/probe/tests/target.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MakeCalibrationImage/512` | CPU | 4.975 ms | 406.33 µs | 4.975 ms | 52,691,308 |
| `MakeCalibrationImage/2048` | CPU | 73.560 ms | 143.58 µs | 73.577 ms | 57,018,649 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Target.KnownSignals` | 41.56 µs | 4.06 µs |
| `Target.RejectSmallAndOversizedTargets` | 20.22 µs | 2.56 µs |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)
