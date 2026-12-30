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
| `EstimateChannelScaling/65536` | CPU | 1.548 ms | 31.16 µs | 1.550 ms | 42,325,339 |
| `EstimateChannelScaling/1048576` | CPU | 24.109 ms | 333.26 µs | 24.109 ms | 43,492,621 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Affine.IdentifyReverseChannelsAndOutputPadding` | 19.70 µs | 40.0 ns |
| `Affine.FlatEvidenceIsInsufficient` | 14.72 µs | 40.0 ns |
| `Affine.NegativeStrideAndNonfiniteSample` | 16.24 µs | 131.0 ns |

</details>

### capture

[Benchmark](../../../apps/probe/benches/capture.cpp) · [Correctness tests](../../../apps/probe/tests/capture.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `InspectNpyInput/65536` | CPU | 1.064 ms | 11.68 µs | 1.064 ms | 61,588,312 |
| `InspectNpyInput/1048576` | CPU | 17.268 ms | 562.81 µs | 17.268 ms | 60,723,285 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Capture.NumericNpyAndWrongCapturePoint` | 44.77 µs | 1.34 µs |
| `Capture.KnownPerChannelQuantization` | 32.37 µs | 111.0 ns |

</details>

### check

[Benchmark](../../../apps/probe/benches/check.cpp) · [Correctness tests](../../../apps/probe/tests/check.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `VerifyHeldInput/65536` | CPU | 2.030 ms | 61.51 µs | 2.030 ms | 32,287,128 |
| `VerifyHeldInput/1048576` | CPU | 31.331 ms | 1.301 ms | 31.331 ms | 33,467,552 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Check.FailDoubleScaleOnHeldInput` | 594.60 µs | 160.0 ns |
| `Check.RejectUnrelatedSourceStaleProfileAndPredictionOnly` | 620.32 µs | 10.11 µs |

</details>

### diff

[Benchmark](../../../apps/probe/benches/diff.cpp) · [Correctness tests](../../../apps/probe/tests/diff.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DiffProbe/1024` | CPU | 29.33 µs | 2.16 µs | 29.33 µs | 34,914,507 |
| `DiffProbe/65536` | CPU | 1.833 ms | 99.25 µs | 1.833 ms | 35,744,238 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Diff.ExtraScaleIsSupportedOnlyByVaryingSignals` | 21.85 µs | 251.0 ns |
| `Diff.EqualPixelsInDifferentOrders` | 21.15 µs | 290.0 ns |
| `Diff.MixedNumericRepresentationsPreserveTheSameMismatch` | 1.473 ms | 22.45 µs |

</details>

### export

[Benchmark](../../../apps/probe/benches/export.cpp) · [Correctness tests](../../../apps/probe/tests/export.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `GenerateOpenCvRecipes/1024` | CPU | 8.112 ms | 872.48 µs | 8.112 ms | 126,238 |
| `GenerateOpenCvRecipes/16384` | CPU | 122.971 ms | 7.352 ms | 122.985 ms | 133,235 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Export.GuardAmbiguityAndUnsupportedInputs` | 42.03 µs | 231.0 ns |
| `Export.FixedNearestCropEmitsBothBackends` | 60.62 µs | 551.0 ns |

</details>

### geometry

[Benchmark](../../../apps/probe/benches/geometry.cpp) · [Correctness tests](../../../apps/probe/tests/geometry.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RenderLetterbox/512` | CPU | 312.14 µs | 18.99 µs | 312.14 µs | 839,826,658 |
| `RenderLetterbox/2048` | CPU | 5.713 ms | 133.24 µs | 5.714 ms | 734,116,003 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Geometry.OddPaddingAndCentralCropUseActualRoundedExtents` | 22.76 µs | 501.0 ns |
| `Geometry.RenderActualCropAndLimitWorkspace` | 39.67 µs | 91.0 ns |

</details>

### infer

[Benchmark](../../../apps/probe/benches/infer.cpp) · [Correctness tests](../../../apps/probe/tests/infer.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RecoverPreprocessing/224` | CPU | 5.670 ms | 516.48 µs | 5.670 ms | 8,848,675 |
| `RecoverPreprocessing/640` | CPU | 43.597 ms | 771.38 µs | 43.598 ms | 9,395,137 |

<details>
<summary>Debug scenarios (5)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Infer.DistinguishSixSpatialAndChannelCombinations` | 11.352 ms | 15.82 µs |
| `Infer.GrayRequestsColorAndSquareResizeNeedsDifferentAspect` | 477.81 µs | 882.0 ns |
| `Infer.OutOfFamilyEvidenceDoesNotForceBestGuess` | 687.58 µs | 4.52 µs |
| `Infer.UnscaledViewsKeepEveryEquivalentHypothesisWithoutScratch` | 230.07 µs | 5.01 µs |
| `Infer.SinglePlaneAndMissingColorInformation` | 27.55 µs | 330.0 ns |

</details>

### layout

[Benchmark](../../../apps/probe/benches/layout.cpp) · [Correctness tests](../../../apps/probe/tests/layout.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SelectBatchImages/4096` | CPU | 2.147 ms | 105.90 µs | 2.146 ms | 1,908,215 |
| `SelectBatchImages/65536` | CPU | 34.348 ms | 1.256 ms | 34.348 ms | 1,907,981 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Layout.TwoCompatibleOrdersStayAmbiguous` | 21.01 µs | 101.0 ns |
| `Layout.SelectSecondNchwSampleWithoutPacking` | 13.93 µs | 71.0 ns |

</details>

### profile

[Benchmark](../../../apps/probe/benches/profile.cpp) · [Correctness tests](../../../apps/probe/tests/profile.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RestoreCalibrationProfile/65536` | CPU | 2.798 ms | 94.31 µs | 2.798 ms | 23,425,979 |
| `RestoreCalibrationProfile/1048576` | CPU | 42.924 ms | 890.89 µs | 42.924 ms | 24,428,889 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Profile.ArchivePinsSourceReferenceAndTolerance` | 827.77 µs | 36.72 µs |
| `Profile.BfloatBitsAndNonfiniteBaseline` | 595.55 µs | 18.29 µs |
| `Profile.UnknownArchiveRevisionIsRejected` | 684.17 µs | 3.44 µs |

</details>

### report

[Benchmark](../../../apps/probe/benches/report.cpp) · [Correctness tests](../../../apps/probe/tests/report.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `DiagnoseAmbiguousChannels/224` | CPU | 3.608 ms | 82.91 µs | 3.608 ms | 13,906,792 |
| `DiagnoseAmbiguousChannels/640` | CPU | 29.235 ms | 2.014 ms | 29.236 ms | 14,010,497 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Report.AmbiguousSignalsDoNotPublishAUniqueEstimate` | 156.52 µs | 3.80 µs |
| `Report.UnknownOutputAndMissingCheckAreExplicit` | 90.68 µs | 5.91 µs |

</details>

### spatial

[Benchmark](../../../apps/probe/benches/spatial.cpp) · [Correctness tests](../../../apps/probe/tests/spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `InferDepthUnits/65536` | CPU | 422.74 µs | 9.53 µs | 422.70 µs | 155,027,739 |
| `InferDepthUnits/1048576` | CPU | 6.937 ms | 246.53 µs | 6.938 ms | 151,146,798 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Spatial.DepthAndHalfPixelEvidence` | 19.83 µs | 1.06 µs |
| `Spatial.VoxelAxesAndIndexBase` | 18.01 µs | 440.0 ns |
| `Spatial.PointAliasesRemainVisible` | 46.13 µs | 3.82 µs |

</details>

### target

[Benchmark](../../../apps/probe/benches/target.cpp) · [Correctness tests](../../../apps/probe/tests/target.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MakeCalibrationImage/512` | CPU | 4.499 ms | 20.50 µs | 4.499 ms | 58,268,589 |
| `MakeCalibrationImage/2048` | CPU | 71.627 ms | 575.48 µs | 71.628 ms | 58,557,240 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Target.KnownSignals` | 44.20 µs | 3.22 µs |
| `Target.RejectSmallAndOversizedTargets` | 18.59 µs | 181.0 ns |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)
