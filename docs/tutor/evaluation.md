# Evaluate saved predictions

[Tutorial](README.md) · [Benchmark reports](../benchmarks/README.md)

Evaluate saved predictions without loading a model. Each object has a
sample ID and an object ID. Store a separate sample roster to include empty
frames. The example uses continuous box coordinates and a score-ordered
matching protocol. The similarity callback receives original row indices.

```cpp
#include <didpix/eval/curve.hpp>
#include <didpix/eval/overlap.hpp>
#include <array>

namespace ev = didpix::eval;

ev::Grid box_report() {
    std::array predictions{ev::Prediction{{4, 17}, 2, 0.9}};
    std::array references{ev::Truth{{4, 5}, 2}};
    std::array boxes{didpix::geo::XYXY{0, 0, 6, 10}};
    std::array truth{didpix::geo::XYXY{0, 0, 10, 10}};
    auto overlap = [&](std::size_t i, std::size_t j) {
        return ev::similarity(boxes[i], truth[j], references[j].use);
    };
    // IoU 0.6 gives one hit at 0.5 and one miss plus one extra at 0.75.
    return ev::evaluate(predictions, references, overlap, std::array{0.5, 0.75});
}
```

| Question | Native API |
| --- | --- |
| Which objects matched? | [match](../../modules/eval/tests/match.cpp) ranks by confidence, applies per-sample class limits, prioritizes regular references and exposes exclusions. [overlap](../../modules/eval/tests/overlap.cpp) covers planar regions, 3D volumes and bird's-eye projections. |
| How accurate are the predictions? | [metric](../../modules/eval/tests/metric.cpp) reports precision, recall, F1 and IoU with reasons for undefined values. [curve](../../modules/eval/tests/curve.cpp) computes per-class AP and mAP across overlap thresholds. |
| Which classes or regions are confused? | [confusion](../../modules/eval/tests/confusion.cpp) counts aligned sample, pixel, point or voxel labels. [segment](../../modules/eval/tests/segment.cpp) scores sparse masks with optional void regions. |
| What changed in space or time? | [depth](../../modules/eval/tests/depth.cpp) reports metric errors and coverage. [pose](../../modules/eval/tests/pose.cpp) scores landmarks and rigid transformations. [track](../../modules/eval/tests/track.cpp) counts identity switches, fragmentation and tracking errors. |
| Which threshold should be frozen? | [threshold](../../modules/eval/tests/threshold.cpp) computes calibration and selective risk. Cost-based selection requires a validation split. |
| Where did a regression occur? | [slice](../../modules/eval/tests/slice.cpp) returns event indices for a source, scene, class or size range. [compare](../../modules/eval/tests/compare.cpp) holds the sample roster and protocol fixed and changes one version at a time. |

The default matching rule is greedy in descending score order, with input
order breaking ties. A score or overlap equal to the threshold qualifies.
Ignored references absorb one detection, crowds can absorb several. AP uses
the interpolated precision envelope at all recall changes or 101 recall
positions. Classes without positive references are excluded from mAP.
These are explicit DidPix protocols. Compatibility with an external benchmark
requires separate validation against its reference evaluator.

Build the evaluation families alone with `-DDIDPIX_COMPONENTS=eval`.
The core metrics, matching and curves also build separately without a
geometry backend, for example with `-DDIDPIX_COMPONENTS=eval.curve`.
