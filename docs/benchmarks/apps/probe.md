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
| `EstimateChannelScaling/65536` | cpu | 1.397 ms | 51.325 µs | 1.397 ms | 46,902,019.8 |
| `EstimateChannelScaling/1048576` | cpu | 21.312 ms | 1.482 ms | 21.311 ms | 49,200,908.0 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Affine.IdentifyReverseChannelsAndOutputPadding` | 27.452 µs | 6.472 µs |
| `Affine.FlatEvidenceIsInsufficient` | 22.723 µs | 5.911 µs |
| `Affine.NegativeStrideAndNonfiniteSample` | 26.480 µs | 311.000 ns |

</details>

<details>
<summary>capture.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/probe/benches/capture.cpp) · [Tests](../../../apps/probe/tests/capture.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `InspectNpyInput/65536` | cpu | 947.222 µs | 38.473 µs | 947.157 µs | 69,187,577.3 |
| `InspectNpyInput/1048576` | cpu | 15.160 ms | 242.305 µs | 15.160 ms | 69,166,867.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Capture.NumericNpyAndWrongCapturePoint` | 67.547 µs | 17.323 µs |
| `Capture.KnownPerChannelQuantization` | 42.340 µs | 5.100 µs |

</details>

<details>
<summary>check.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/probe/benches/check.cpp) · [Tests](../../../apps/probe/tests/check.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `VerifyHeldInput/65536` | cpu | 1.607 ms | 54.856 µs | 1.607 ms | 40,787,760.9 |
| `VerifyHeldInput/1048576` | cpu | 24.185 ms | 375.627 µs | 24.185 ms | 43,356,822.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Check.FailDoubleScaleOnHeldInput` | 855.845 µs | 13.115 µs |
| `Check.RejectUnrelatedSourceStaleProfileAndPredictionOnly` | 884.089 µs | 39.114 µs |

</details>

<details>
<summary>diff.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/probe/benches/diff.cpp) · [Tests](../../../apps/probe/tests/diff.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DiffProbe/1024` | cpu | 24.927 µs | 3.526 µs | 24.924 µs | 41,080,208.5 |
| `DiffProbe/65536` | cpu | 1.385 ms | 38.586 µs | 1.385 ms | 47,307,302.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Diff.ExtraScaleIsSupportedOnlyByVaryingSignals` | 25.568 µs | 2.845 µs |
| `Diff.EqualPixelsInDifferentOrders` | 25.167 µs | 471.000 ns |
| `Diff.MixedNumericRepresentationsPreserveTheSameMismatch` | 1.847 ms | 159.461 µs |

</details>

<details>
<summary>export.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/probe/benches/export.cpp) · [Tests](../../../apps/probe/tests/export.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `GenerateOpenCvRecipes/1024` | cpu | 6.806 ms | 784.926 µs | 6.806 ms | 150,450.5 |
| `GenerateOpenCvRecipes/16384` | cpu | 99.252 ms | 4.428 ms | 99.252 ms | 165,075.5 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Export.GuardAmbiguityAndUnsupportedInputs` | 49.203 µs | 120.000 ns |
| `Export.FixedNearestCropEmitsBothBackends` | 82.325 µs | 9.357 µs |

</details>

<details>
<summary>geometry.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/probe/benches/geometry.cpp) · [Tests](../../../apps/probe/tests/geometry.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RenderLetterbox/512` | cpu | 277.683 µs | 16.694 µs | 277.678 µs | 944,040,186.6 |
| `RenderLetterbox/2048` | cpu | 4.822 ms | 462.955 µs | 4.823 ms | 869,773,837.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Geometry.OddPaddingAndCentralCropUseActualRoundedExtents` | 29.746 µs | 7.544 µs |
| `Geometry.RenderActualCropAndLimitWorkspace` | 66.125 µs | 6.232 µs |

</details>

<details>
<summary>infer.cpp · 2 kernels · 5 scenarios</summary>

[Benchmark](../../../apps/probe/benches/infer.cpp) · [Tests](../../../apps/probe/tests/infer.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RecoverPreprocessing/224` | cpu | 4.523 ms | 228.570 µs | 4.523 ms | 11,092,596.6 |
| `RecoverPreprocessing/640` | cpu | 37.091 ms | 1.657 ms | 37.421 ms | 11,043,197.1 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Infer.DistinguishSixSpatialAndChannelCombinations` | 16.031 ms | 117.912 µs |
| `Infer.GrayRequestsColorAndSquareResizeNeedsDifferentAspect` | 561.459 µs | 16.931 µs |
| `Infer.OutOfFamilyEvidenceDoesNotForceBestGuess` | 811.171 µs | 84.750 µs |
| `Infer.UnscaledViewsKeepEveryEquivalentHypothesisWithoutScratch` | 234.813 µs | 51.788 µs |
| `Infer.SinglePlaneAndMissingColorInformation` | 34.134 µs | 8.897 µs |

</details>

<details>
<summary>layout.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/probe/benches/layout.cpp) · [Tests](../../../apps/probe/tests/layout.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `SelectBatchImages/4096` | cpu | 1.576 ms | 74.680 µs | 1.576 ms | 2,599,252.6 |
| `SelectBatchImages/65536` | cpu | 24.820 ms | 266.100 µs | 24.822 ms | 2,640,398.9 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Layout.TwoCompatibleOrdersStayAmbiguous` | 30.758 µs | 3.447 µs |
| `Layout.SelectSecondNchwSampleWithoutPacking` | 18.966 µs | 3.217 µs |

</details>

<details>
<summary>profile.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/probe/benches/profile.cpp) · [Tests](../../../apps/probe/tests/profile.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `RestoreCalibrationProfile/65536` | cpu | 2.328 ms | 108.594 µs | 2.328 ms | 28,154,318.4 |
| `RestoreCalibrationProfile/1048576` | cpu | 33.747 ms | 434.577 µs | 33.747 ms | 31,071,666.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Profile.ArchivePinsSourceReferenceAndTolerance` | 961.976 µs | 169.790 µs |
| `Profile.BfloatBitsAndNonfiniteBaseline` | 879.179 µs | 94.679 µs |
| `Profile.UnknownArchiveRevisionIsRejected` | 1.116 ms | 96.703 µs |

</details>

<details>
<summary>report.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/probe/benches/report.cpp) · [Tests](../../../apps/probe/tests/report.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `DiagnoseAmbiguousChannels/224` | cpu | 2.914 ms | 94.223 µs | 2.913 ms | 17,221,736.5 |
| `DiagnoseAmbiguousChannels/640` | cpu | 23.295 ms | 178.987 µs | 23.314 ms | 17,583,266.7 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Report.AmbiguousSignalsDoNotPublishAUniqueEstimate` | 179.899 µs | 22.922 µs |
| `Report.UnknownOutputAndMissingCheckAreExplicit` | 114.446 µs | 20.940 µs |

</details>

<details>
<summary>spatial.cpp · 2 kernels · 3 scenarios</summary>

[Benchmark](../../../apps/probe/benches/spatial.cpp) · [Tests](../../../apps/probe/tests/spatial.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `InferDepthUnits/65536` | cpu | 288.849 µs | 13.087 µs | 288.834 µs | 226,886,506.4 |
| `InferDepthUnits/1048576` | cpu | 5.132 ms | 138.109 µs | 5.132 ms | 204,314,407.4 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Spatial.DepthAndHalfPixelEvidence` | 22.533 µs | 1.433 µs |
| `Spatial.VoxelAxesAndIndexBase` | 21.090 µs | 3.747 µs |
| `Spatial.PointAliasesRemainVisible` | 55.615 µs | 8.335 µs |

</details>

<details>
<summary>target.cpp · 2 kernels · 2 scenarios</summary>

[Benchmark](../../../apps/probe/benches/target.cpp) · [Tests](../../../apps/probe/tests/target.cpp)

| Release kernel | Clock | Median | MAD | Wall | Units/s |
| --- | --- | ---: | ---: | ---: | ---: |
| `MakeCalibrationImage/512` | cpu | 4.922 ms | 27.007 µs | 4.922 ms | 53,258,023.9 |
| `MakeCalibrationImage/2048` | cpu | 80.687 ms | 551.407 µs | 80.721 ms | 51,982,329.6 |

| Debug scenario | Median wall | MAD |
| --- | ---: | ---: |
| `Target.KnownSignals` | 65.534 µs | 8.716 µs |
| `Target.RejectSmallAndOversizedTargets` | 36.539 µs | 2.554 µs |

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
