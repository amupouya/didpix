#pragma once

/// @file
/// @brief Evaluate aligned metric depth while retaining source pixels and validity.

#include <didpix/apps/evaluator/roster.hpp>
#include <didpix/eval/depth.hpp>

namespace didpix::apps::evaluator {

/// One full aligned grid, in row-major order. Omit readings only by marking
/// them invalid. Pixel positions remain stable under missing predictions.
struct DepthPair {
    data::Ref sample;
    data::Version calibration;
    size_t width, height;
    std::span<const scene::Reading> prediction, truth;
};

struct Pixel {
    size_t x, y;
    double signed_error_m;
};

struct DepthScore {
    data::Ref sample;
    data::Version calibration;
    eval::DepthReport score;
    std::optional<Pixel> worst;
};

struct Depth {
    double factor;
    std::vector<DepthScore> samples;
    size_t valid, paired;
    eval::Metric coverage, mae_m, rmse_m, abs_relative, delta;
};

/// Pool by valid pixel counts rather than averaging image means. A valid
/// reading without physical scale cannot participate in metric scoring.
[[nodiscard]] Depth depth(const Roster &roster, std::span<const DepthPair> pairs,
                          double factor = 1.25, data::Limits limits = {});

} // namespace didpix::apps::evaluator
