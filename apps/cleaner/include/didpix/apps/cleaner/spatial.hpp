#pragma once

/// @file
/// @brief Source-indexed duplicate, radius outlier and aligned depth evidence.

#include <didpix/data/sample.hpp>
#include <didpix/scene/cloud.hpp>
#include <didpix/scene/depth.hpp>

namespace didpix::apps::cleaner {

enum class Fault { nonfinite, duplicate, isolated, invalid_depth, unmeasured, misaligned };

/// A review suggestion keeps the original element ID. It never replaces a
/// point with its voxel center or discards the original depth measurement.
struct Finding {
    scene::Ref ref;
    Fault fault;
    std::optional<scene::Ref> duplicate_of = {};
    std::optional<double> residual_m = {};
};

/// Radius is measured in the shared frame. Coincident copies do not count
/// towards support. The first occurrence represents each distinct position.
[[nodiscard]] std::vector<Finding> points(std::span<const scene::Point> input, double radius,
                                          std::size_t neighbors = 1,
                                          std::size_t comparisons = 1u << 24,
                                          data::Limits limits = {});
/// Readings must share the same camera and pixel grid. Preserve absolute
/// row-major indices across blocks. Missing metric alignment stays unknown.
[[nodiscard]] std::vector<Finding> depths(scene::Source source, scene::Id first_pixel,
                                          std::span<const scene::Reading> input,
                                          std::span<const scene::Reading> reference = {},
                                          double tolerance_m = .05, data::Limits limits = {});

} // namespace didpix::apps::cleaner
