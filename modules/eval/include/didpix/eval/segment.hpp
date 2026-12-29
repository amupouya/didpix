#pragma once

/// @file
/// @brief Binary segmentation in 2D and 3D with explicit void regions.

#include <didpix/eval/match.hpp>
#include <didpix/mask/runs.hpp>

namespace didpix::eval {
struct Segmentation {
    Counts counts;
    Rates metrics;
    /// Dice equals foreground F1. Empty foreground has no defined Dice or IoU.
    Metric dice;
};

/// Exclude void cells from both operands. The scratch limit bounds each
/// masked set of runs, with no dense allocation or expansion to voxels.
[[nodiscard]] Segmentation segment(const mask::Runs &prediction, const mask::Runs &reference,
                                   const mask::Runs *ignore = nullptr, size_t max_runs = 1u << 22,
                                   std::stop_token stop = {});
/// For instance matching, empty masks are invalid. Crowd uses the fraction
/// of the predicted area covered by the reference.
[[nodiscard]] double similarity(const mask::Runs &prediction, const mask::Runs &reference,
                                Use use = Use::regular, std::stop_token stop = {});
} // namespace didpix::eval
