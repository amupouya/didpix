# probe · workflows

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
