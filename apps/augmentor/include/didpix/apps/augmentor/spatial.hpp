#pragma once

/// @file
/// @brief Resolve physical motion once for linked points, annotations and calibrated views.

#include <didpix/apps/augmentor/image.hpp>
#include <didpix/pipe/labels.hpp>
#include <didpix/pipe/spatial.hpp>

namespace didpix::apps::augmentor {

struct Interval {
    double low = 0, high = 0;
};

struct Motion {
    pipe::Motion mode;
    geo::Frame from, to;
    geo::Vec3 axis{0, 0, 1};
    Interval radians = {}, x_m = {}, y_m = {}, z_m = {};
};

/// Record the returned concrete pose for reuse across the entire sensor group.
[[nodiscard]] pipe::Spatial motion(pipe::Scope scope, pipe::Origin calibration, Motion ranges);

struct Camera {
    scene::Source observation;
    geo::Pose world_to_sensor;
    scene::Optics optics;
};

struct View {
    Camera camera;
    std::span<const Mapping> maps = {};
};

struct Spatial {
    pipe::Spatial motion;
    std::vector<geo::Point3> points;
    std::vector<pipe::Derived> labels;
    std::vector<Camera> cameras;
};

/// Poses and physical labels must share the source frame. Image placements
/// adjust intrinsics using the exact pixel convention from image execution.
[[nodiscard]] Spatial spatial(const pipe::Spatial &transform, pipe::Origin calibration,
                              std::span<const geo::Point3> points,
                              std::span<const pipe::Label> labels = {},
                              std::span<const View> views = {}, data::Limits limits = {});

} // namespace didpix::apps::augmentor
