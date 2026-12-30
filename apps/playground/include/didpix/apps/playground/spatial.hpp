#pragma once

/// @file
/// @brief Inspect physical motion, clipping planes and sparse voxel representatives.

#include <didpix/data/sample.hpp>
#include <didpix/pipe/spatial.hpp>
#include <didpix/pipe/labels.hpp>

namespace didpix::apps::playground {

struct Spatial {
    pipe::Spatial motion;
    std::vector<geo::Point3> points;
    std::vector<size_t> source_rows;
    std::vector<pipe::Derived> labels;
    std::vector<geo::Pose> cameras;
};

/// Keep points on or behind each outward plane in the destination frame.
/// Clipping affects display only. Preserve complete transformed annotations
/// and the original row of every visible point.
[[nodiscard]] Spatial spatial(pipe::Spatial motion, std::span<const geo::Point3> points,
                              std::span<const pipe::Label> labels = {},
                              std::span<const geo::Pose> cameras = {},
                              std::span<const geo::Plane> planes = {}, data::Limits limits = {});

/// A display selection in the common destination frame. A selected voxel
/// resolves to every original contributor, independent of input order.
class Cloud {
public:
    Cloud(std::span<const scene::Sweep> sweeps, geo::Grid3 grid, size_t max_points,
          std::stop_token stop = {});

    [[nodiscard]] const pipe::Representatives &preview() const & noexcept { return rows_; }

    const pipe::Representatives &preview() const && = delete;
    [[nodiscard]] std::span<const scene::Ref> members(size_t row) const &;
    std::span<const scene::Ref> members(size_t) const && = delete;

private:
    pipe::Representatives rows_;
};

} // namespace didpix::apps::playground
