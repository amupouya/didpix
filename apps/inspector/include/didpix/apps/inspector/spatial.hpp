#pragma once

/// @file
/// @brief Check source conventions and calibration requirements against named model inputs.

#include <didpix/model/compat.hpp>

namespace didpix::apps::inspector {

enum class Kind { points, cameras, depth, calibration, other };

struct Requirement {
    Kind kind;
    /// Name, axes, field order, sensor order, unit and frame come from the adapter.
    model::Port port;
};

struct Spatial {
    std::vector<model::Finding> issues;
    std::map<std::string, model::Dim> point_counts;
    std::vector<std::string> missing_calibration;
};

/// P identifies the point-count axis, F the feature axis and V the view axis.
/// Only explicitly classified inputs acquire spatial conventions.
[[nodiscard]] Spatial spatial(const model::Signature &signature,
                              std::span<const Requirement> required,
                              std::span<const model::Port> supplied, std::stop_token stop = {});

} // namespace didpix::apps::inspector
