#pragma once

/// @file
/// @brief Resolve versioned sensor observations and inspect projected and registered depth
/// evidence.

#include <didpix/apps/playground/run.hpp>
#include <didpix/pipe/spatial.hpp>

namespace didpix::apps::playground {

struct Alignment {
    pipe::CameraLink link;
    std::optional<scene::Optics> source;
};

/// Resolve the two acquisition times and optional rig trajectory. Missing
/// observations or stale calibration yield no link. No pose is extrapolated.
[[nodiscard]] std::optional<Alignment> align(pipe::SensorSample source, pipe::SensorSample target,
                                             const scene::Trajectory *trajectory = nullptr,
                                             std::uint64_t gap_ns = 0);

/// Transform target camera intrinsics through every image placement, preserving
/// the original calibration and its pixel-center convention.
[[nodiscard]] Alignment adapt(Alignment alignment, scene::Source observation, const Result &result);

struct Projections {
    std::vector<scene::Projection> points;
    size_t visible = 0, missing = 0, behind = 0, outside = 0, horizon = 0, nonfinite = 0;
};

[[nodiscard]] Projections project(const Alignment &alignment, std::span<const geo::Point3> points,
                                  geo::Presence valid = {}, data::Limits limits = {});

struct Depth {
    geo::Extent2 size;
    scene::Registration coverage;
    std::vector<std::optional<scene::Registered>> pixels;
};

/// Retain the winning source pixel for each visible target pixel.
[[nodiscard]] Depth register_depth(const Alignment &alignment, const scene::Depth &depth,
                                   data::Limits limits = {});

} // namespace didpix::apps::playground
