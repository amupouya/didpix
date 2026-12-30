#pragma once

/// @file
/// @brief Retune recoverable confidence cutoffs and record suppression witnesses.

#include <didpix/apps/inference/run.hpp>
#include <didpix/predict/nms.hpp>
#include <map>

namespace didpix::apps::inference {

using Policy = predict::Cutoffs;

struct Decision {
    Policy policy;
    std::vector<size_t> below;
    /// All indices address the original source-coordinate regions.
    predict::Selection selection;
    Duration elapsed;
};

/// Ranking and channel exclusions remain fixed. Lowering a channel floor
/// requires decoding again from the original output.
[[nodiscard]] Decision tune(const predict::Profile &profile, std::span<const predict::Region> rows,
                            Policy policy = {}, std::stop_token stop = {});

} // namespace didpix::apps::inference
