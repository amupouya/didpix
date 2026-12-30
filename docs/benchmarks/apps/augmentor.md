# augmentor · workflows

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
| `StreamSeededCrops/256` | CPU | 4.512 ms | 338.90 µs | 4.512 ms | 56,741 |
| `StreamSeededCrops/4096` | CPU | 70.685 ms | 1.498 ms | 70.751 ms | 57,947 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Batch.StreamCartesianProductWithReproducibleEvidence` | 358.82 µs | 12.07 µs |
| `Batch.StopBetweenVariationsAndPropagateSinkFailure` | 62.10 µs | 180.0 ns |

</details>

### dropout

[Benchmark](../../../apps/augmentor/benches/dropout.cpp) · [Correctness tests](../../../apps/augmentor/tests/dropout.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SubsampleSweep/16384` | CPU | 2.913 ms | 302.72 µs | 2.913 ms | 5,624,169 |
| `SubsampleSweep/262144` | CPU | 49.551 ms | 4.640 ms | 49.552 ms | 5,290,340 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Dropout.SeparateMissingAndDeliberatelyRemovedSensors` | 110.83 µs | 1.13 µs |
| `Dropout.PreserveSparseIdentitiesAndSelectionVisibility` | 104.62 µs | 1.05 µs |
| `Dropout.PreventCrossSceneReplayWithSameNumericSensorId` | 51.52 µs | 461.0 ns |

</details>

### export

[Benchmark](../../../apps/augmentor/benches/export.cpp) · [Correctness tests](../../../apps/augmentor/tests/export.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ExportChosenWindows/1024` | CPU | 1.381 ms | 53.40 µs | 1.384 ms | 741,586 |
| `ExportChosenWindows/16384` | CPU | 22.210 ms | 832.62 µs | 22.211 ms | 737,678 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Export.ExportActualChoicesAndExcludeSkippedSteps` | 112.69 µs | 4.12 µs |
| `Export.NeverSupplyPartialPrograms` | 54.49 µs | 1.76 µs |

</details>

### image

[Benchmark](../../../apps/augmentor/benches/image.cpp) · [Correctness tests](../../../apps/augmentor/tests/image.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReflectPixels/512` | CPU | 108.17 µs | 13.90 µs | 108.16 µs | 2,423,548,110 |
| `ReflectPixels/2048` | CPU | 3.353 ms | 384.29 µs | 3.359 ms | 1,250,938,434 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Image.WarpAndPhotometryUseOriginalPixelsEveryTime` | 189.52 µs | 3.34 µs |
| `Image.IdentityBorrowsAndRejectsChangedRevision` | 23.59 µs | 211.0 ns |

</details>

### labels

[Benchmark](../../../apps/augmentor/benches/labels.cpp) · [Correctness tests](../../../apps/augmentor/tests/labels.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `MeasureCropVisibility/1024` | CPU | 412.82 µs | 51.20 µs | 413.16 µs | 2,480,489 |
| `MeasureCropVisibility/16384` | CPU | 9.326 ms | 736.34 µs | 9.327 ms | 1,756,817 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Labels.RetainLostSourcesAndDisconnectedFragmentsAcrossWarps` | 168.76 µs | 7.65 µs |
| `Labels.PreservePartialBoxAndRejectStaleInput` | 29.20 µs | 691.0 ns |
| `Labels.NoWarpMeasuresRotatedPolygonAndSparseMaskWithoutLosingIdentity` | 85.65 µs | 2.08 µs |

</details>

### policy

[Benchmark](../../../apps/augmentor/benches/policy.cpp) · [Correctness tests](../../../apps/augmentor/tests/policy.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReassessVisibility/1024` | CPU | 72.95 µs | 5.17 µs | 72.95 µs | 14,036,657 |
| `ReassessVisibility/16384` | CPU | 3.390 ms | 433.43 µs | 3.390 ms | 4,832,371 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Policy.FourMissingObjectsAndTwoRecoveriesWithoutResampling` | 238.21 µs | 5.94 µs |
| `Policy.MissingEvidenceAndStaleSchema` | 34.67 µs | 421.0 ns |
| `Policy.StrongerLaterActionWinsAndCannotBeUndoneByARecovery` | 30.86 µs | 81.0 ns |

</details>

### recipe

[Benchmark](../../../apps/augmentor/benches/recipe.cpp) · [Correctness tests](../../../apps/augmentor/tests/recipe.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ValidateDistributions/256` | CPU | 22.29 µs | 261.5 ns | 22.28 µs | 11,484,691 |
| `ValidateDistributions/4096` | CPU | 1.371 ms | 227.85 µs | 1.372 ms | 2,986,582 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Recipe.PreserveOrderAndValidateEveryAlternative` | 46.66 µs | 90.0 ns |
| `Recipe.RejectImpossibleInputsBeforeDrawing` | 38.74 µs | 0.0 ns |

</details>

### replay

[Benchmark](../../../apps/augmentor/benches/replay.cpp) · [Correctness tests](../../../apps/augmentor/tests/replay.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `RebuildChosenCrops/1024` | CPU | 331.46 µs | 181.50 µs | 331.46 µs | 3,089,395 |
| `RebuildChosenCrops/16384` | CPU | 8.973 ms | 469.65 µs | 8.972 ms | 1,825,985 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Replay.ReuseRecordedWindowAndThreshold` | 120.97 µs | 1.40 µs |
| `Replay.RejectStaleDataAndExcludeSkippedSteps` | 33.36 µs | 250.0 ns |
| `Replay.ReopenConcreteHostChoicesWithoutRedrawing` | 144.03 µs | 251.0 ns |

</details>

### report

[Benchmark](../../../apps/augmentor/benches/report.cpp) · [Correctness tests](../../../apps/augmentor/tests/report.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `AggregateSurvival/1024` | CPU | 507.71 µs | 30.73 µs | 507.78 µs | 2,016,908 |
| `AggregateSurvival/16384` | CPU | 11.308 ms | 2.341 ms | 11.317 ms | 1,448,920 |

<details>
<summary>Debug scenarios (3)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Report.RareClassAndFirstLossDenominatorsAcrossSeeds` | 63.81 µs | 40.0 ns |
| `Report.CountMultipleShapesOnceAndRefuseMixedPolicies` | 33.77 µs | 120.0 ns |
| `Report.CountStageExitsWithoutReenteringRemovedObjects` | 933.81 µs | 26.53 µs |

</details>

### sample

[Benchmark](../../../apps/augmentor/benches/sample.cpp) · [Correctness tests](../../../apps/augmentor/tests/sample.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `SampleStages/4` | CPU | 45.97 µs | 5.23 µs | 45.96 µs | 87,021 |
| `SampleStages/64` | CPU | 709.85 µs | 57.51 µs | 709.76 µs | 90,160 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Sample.SkippedResizeAndZeroWeightsCannotAffectCrop` | 108.70 µs | 1.39 µs |
| `Sample.SharedSubjectsAndIndependentVariations` | 363.90 µs | 32.49 µs |

</details>

### spatial

[Benchmark](../../../apps/augmentor/benches/spatial.cpp) · [Correctness tests](../../../apps/augmentor/tests/spatial.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `ReframePointCloud/65536` | CPU | 1.624 ms | 255.05 µs | 1.624 ms | 40,356,074 |
| `ReframePointCloud/1048576` | CPU | 46.414 ms | 5.884 ms | 46.604 ms | 22,591,570 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Spatial.ReframeAllTargetsAndRetainProjectedPixelAfterCrop` | 97.34 µs | 311.0 ns |
| `Spatial.FixedFramePerturbationAndInvalidMotions` | 138.38 µs | 822.0 ns |

</details>

### synthetic

[Benchmark](../../../apps/augmentor/benches/synthetic.cpp) · [Correctness tests](../../../apps/augmentor/tests/synthetic.cpp)

| Case | Clock | Median | MAD | Wall | Units/s |
|:---|:---|---:|---:|---:|---:|
| `GenerateBoundaryMarkers/512` | CPU | 5.662 ms | 477.65 µs | 5.662 ms | 46,298,742 |
| `GenerateBoundaryMarkers/2048` | CPU | 84.643 ms | 8.766 ms | 84.659 ms | 49,552,718 |

<details>
<summary>Debug scenarios (2)</summary>

| Scenario | Median wall | MAD |
|:---|---:|---:|
| `Synthetic.FourKnownBoundaryMarkersAndHoldoutProtection` | 21.08 µs | 631.0 ns |
| `Synthetic.OpaquePatchTracksFullPartialAndUnaffectedTargets` | 35.60 µs | 1.82 µs |

</details>

[All reports](../README.md) · [Reproduce locally](../../../benches/README.md)
