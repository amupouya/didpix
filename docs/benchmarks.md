# Mask editing and sensor review

**12 workloads · 9 paired runs each · 1 CPU thread**

On the COCO validation set, partitioning 5,000 prepared foreground masks
took **133.7 ms** at the median, down from **265.2 ms**. The input contains
3,732,934 scanline intervals from 36,781 instance annotations. The timed
operation starts with those intervals in memory and ends after the tile
grids have been destroyed. Decoding and file I/O are outside the measurement.

[Reproduce these workloads](../benches/README.md#brush-strokes-mask-tiling-and-sensor-review)
· [Mask implementation](../modules/mask/src)
· [Review implementation](../apps/review/src/spatial.cpp)

The corresponding Debug build passed 1,362 tests, including 61 architecture
checks. A separate three-repeat scenario run covered 59 tests across the five
affected test targets. Scenario durations include setup and assertions and
are excluded from the kernel tables.

## How to read the measurements

Each timing is the median CPU time in milliseconds for one complete invocation.
The number after ± is the median absolute deviation across nine runs.
The reduction is the median of the nine paired reductions. Computing a
percentage directly from the displayed medians can give a different value.
The last column counts individual pairs where the new version took less time.

| Mask workload | Before (ms) | After (ms) | Reduction | Faster pairs |
|:---|---:|---:|---:|---:|
| COCO val2017 · 5,000 masks | 265.203 ± 15.985 | 133.694 ± 9.122 | **51.0%** | 9/9 |
| Volume · 4,095 × 253 × 33 | 28.329 ± 3.815 | 8.604 ± 0.927 | 67.3% | 9/9 |
| Square · 8,192² | 39.253 ± 2.780 | 11.018 ± 1.275 | 70.1% | 9/9 |
| Square · 4,096² | 7.419 ± 0.958 | 2.499 ± 0.311 | 64.8% | 9/9 |
| Square · 1,024² | 0.314 ± 0.019 | 0.128 ± 0.010 | 58.5% | 9/9 |
| Disjoint disks · 65,536 stamps | 36.328 ± 2.031 | 11.179 ± 0.877 | **70.0%** | 9/9 |
| Disjoint disks · 4,096 stamps | 2.407 ± 0.100 | 0.606 ± 0.085 | 76.1% | 9/9 |
| Revisited disks · 65,536 stamps | 46.167 ± 1.146 | 22.178 ± 1.453 | 52.7% | 9/9 |

| Sensor observations | Before (ms) | After (ms) | Reduction | Faster pairs |
|:---|---:|---:|---:|---:|
| 262,144 complete | 38.503 ± 2.498 | 28.810 ± 2.141 | 24.6% | 8/9 |
| 262,144 with gaps | 22.736 ± 2.480 | 18.710 ± 1.991 | 17.8% | 9/9 |
| 65,536 complete | 10.197 ± 0.661 | 7.137 ± 0.494 | 23.4% | 9/9 |
| 4,096 complete | 0.641 ± 0.089 | 0.470 ± 0.047 | 21.9% | 8/9 |

### Exact mask check

An additional check mapped all 6,556,547 tile fragments back to source
coordinates. Each fragment was contained in one original run. Each tile
owns disjoint cells and its runs cannot overlap, so equal foreground area
per image proves that no cells were lost. All 5,000 masks passed, covering
411,940,137 foreground pixels. This check ran outside the timed loops.

## Why the work changed

**Brush.** A scanline is identified by its plane and row. Intervals on
different scanlines cannot overlap. Prefix offsets assign each row a
disjoint slice of the output buffer. For N intervals distributed across
L lines with row lengths kᵢ, ordering costs O(N + L + Σ kᵢ log kᵢ)
in the worst case, with a linear scan for already ordered rows. When
L exceeds the stamp count or 2²⁰, the sparse path keeps the global sort
and avoids scratch proportional to the grid height or depth.

**Tiles.** Splitting a run consumes the smaller of its remaining length
and the distance to the next seam. This preserves the union and assigns
each cell exactly once. A 256-entry table retains recent builder addresses
for the duration of a partition. Every hit compares all three key coordinates.
For F fragments, M misses and T occupied tiles, finding builders takes
O(F + M log(T + 1)). Collisions fall back to the ordered map. Final grid
construction still has its own cost.

**Sensor review.** Camera projection already transforms each present point
to camera space. Reusing the signed Z coordinate removes one pose transform
per visible point with depth evidence. A prepared camera also lets review
consume observations directly without gathering separate point and presence
arrays. The operation remains linear in observation count.

## Camera and pose controls

Review now gets pixel coordinates and signed depth in one pass. During
development, returning that larger record for pixel-only batches increased
time by about 25% on 262,144 points. That design was discarded. The final
batch API writes only the requested projection. The frame converter also
skips division when the destination scale is exactly one meter per unit.
Other unit conversions retain the original divisions and overflow checks.

These controls used 11 alternating pairs with a 60 ms minimum target.
A positive change means more CPU time. The calibration lookup and basis
construction controls do not use the changed projection path. Small changes
in either direction were common, including on these controls.

| Operation | Before (ms) | After (ms) | Paired change | Slower pairs |
|:---|---:|---:|---:|---:|
| Calibration lookup · 4,096 | 0.022 | 0.024 | +1.3% | 6/11 |
| Calibration lookup · 65,536 | 0.358 | 0.358 | -0.3% | 5/11 |
| Pixel projection · 65,536 | 3.319 | 3.304 | -4.6% | 3/11 |
| Pixel projection · 262,144 | 13.137 | 12.337 | -4.9% | 2/11 |
| Rotated projection · 262,144 | 13.460 | 13.505 | -1.4% | 4/11 |
| Basis construction · 4,096 | 0.451 | 0.462 | +0.2% | 7/11 |
| Basis construction · 65,536 | 7.220 | 7.238 | +2.8% | 6/11 |
| Transform to meters · 262,144 | 4.902 | 4.384 | -6.2% | 3/11 |
| Transform to centimeters · 262,144 | 4.945 | 4.826 | -1.4% | 5/11 |

For the camera controls, compile the same batch cases in both builds.
Exclude the new `ProjectWithDepth` case when the baseline lacks `Projector`.
For the pose controls, use the same `modules/geo/benches/frames.cpp` file.
The rotated input varies X and Y across the batch and applies a half-turn.
The rotated projection has a slightly higher absolute median and a small
negative paired change. It provides no clear evidence of a speedup.

## Measurement conditions and limits

The comparison uses production sources from `6d2c2f4` and `8f336d2`.
Both sides used the
same benchmark drivers, an AMD Ryzen 7 3750H, one pinned logical CPU,
Linux x86-64, GCC 15.2 and a Release build with `-O3 -DNDEBUG`.
The 12 primary Google Benchmark cases used a 55 ms minimum target per case
with a checked warmup.
The runner alternated build order across pairs. CPU frequency scaling was
enabled. Two individual sensor measurements were slower.

Only the COCO row uses dataset annotations. The remaining workloads are
controlled inputs. The COCO oracle independently counts occupied blocks
from dense pixels. Separate native tests check individual cells, clipping,
tile seams, depth units and missing evidence. These figures describe the
listed CPU operations on this machine. They do not measure an interactive
session, GPU execution or relative performance against another product.

## Earlier regression watchlist

A separate screening run revisited 18 workloads originally flagged against
the older `511aa86` baseline. The three workloads selected for this change
all had lower paired CPU times on the final run. Four other cases had
positive paired changes. The table includes the previous screening pass
to show how much these observations moved between runs.

| Workload | Previous screening | Final screening | Slower pairs in final run |
|:---|---:|---:|---:|
| Trace diff · 65,536 | −4.9% | +5.7% | 6/9 |
| Tile extraction · 8,192 | −2.4% | +5.7% | 6/9 |
| Global quantization · 163,840 | +7.1% | +3.0% | 6/9 |
| FP16 encoding · 65,536 | +2.7% | +0.3% | 5/9 |

These are separate diagnostics with a 40 ms minimum target. The screening
compares historical binaries and includes changes outside this patch.
Use the matched-driver comparisons above for the effects of the three
targeted changes. The screening data does not establish a project-wide
speedup or isolate the cause of the four positive changes.
