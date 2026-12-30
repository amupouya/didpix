#pragma once

/// @file
/// @brief Isolate label and model changes with shared immutable evidence.

#include <didpix/apps/evaluator/detect.hpp>
#include <didpix/eval/compare.hpp>

namespace didpix::apps::evaluator {

struct Change {
    eval::Change axis;
    data::Version before, after, fixed;
    data::Version cohort, schema;
    size_t samples;
    eval::Rates old_rates, new_rates;
    /// Each source corresponds to the difference at the same offset. Error
    /// offsets resolve against the original before and after detections.
    std::vector<data::Ref> sources;
    std::vector<eval::Difference> differences;
};

/// Derive one input with Evidence::relabel or Evidence::repredict. Reusing
/// the same version numbers on independent buffers does not prove equality.
[[nodiscard]] Change compare(const Detection &before, const Detection &after,
                             data::Limits limits = {});

} // namespace didpix::apps::evaluator
