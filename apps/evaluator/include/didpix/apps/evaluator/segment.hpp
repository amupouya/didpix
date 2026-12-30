#pragma once

/// @file
/// @brief Score aligned sparse masks with explicit void regions and per-sample evidence.

#include <didpix/apps/evaluator/roster.hpp>
#include <didpix/eval/segment.hpp>

namespace didpix::apps::evaluator {

/// Borrowed for the duration of segment(). Use empty runs for known background.
/// Unknown regions are excluded on both sides.
struct MaskPair {
    data::Ref sample;
    const mask::Runs &prediction;
    const mask::Runs &truth;
    const mask::Runs *ignore = nullptr;
};

struct MaskScore {
    data::Ref sample;
    mask::Shape shape;
    eval::Segmentation score;
};

struct Segments {
    std::vector<MaskScore> samples;
    eval::Segmentation pooled;
    eval::Metric mean_iou;
};

/// One pair per roster row in canonical order. Pooled scores weight cells,
/// while mean IoU gives equal weight to each defined sample.
[[nodiscard]] Segments segment(const Roster &roster, std::span<const MaskPair> pairs,
                               size_t max_runs = 1u << 22, data::Limits limits = {});

} // namespace didpix::apps::evaluator
