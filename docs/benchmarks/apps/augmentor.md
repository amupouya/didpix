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
