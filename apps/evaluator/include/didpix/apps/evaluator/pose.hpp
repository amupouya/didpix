#pragma once

/// @file
/// @brief Measure 2D and 3D landmarks and rigid poses on identified objects.

#include <didpix/apps/evaluator/roster.hpp>
#include <didpix/eval/pose.hpp>

namespace didpix::apps::evaluator {

struct Subject {
    data::Ref sample;
    eval::Id object;
    auto operator<=>(const Subject &) const = default;
};

template <class Point>
struct Landmarks {
    Subject subject;
    std::span<const eval::Joint<Point>> joints;
};

struct JointScore {
    Subject subject;
    eval::JointReport score;
};

struct Poses {
    /// An absent frame indicates original pixels. Physical distances are meters.
    std::optional<geo::Frame> frame;
    std::vector<JointScore> subjects;
    size_t eligible, paired;
    eval::Metric coverage, pck, mean_distance;
};

[[nodiscard]] Poses pose(const Roster &roster, std::span<const Landmarks<geo::Point2>> subjects,
                         double tolerance_px, bool occluded = false, data::Limits limits = {});
[[nodiscard]] Poses pose(const Roster &roster, std::span<const Landmarks<geo::Point3>> subjects,
                         geo::Frame frame, double tolerance_m, bool occluded = false,
                         data::Limits limits = {});

struct Transform {
    Subject subject;
    geo::Pose prediction, truth;
};

struct PoseError {
    Subject subject;
    geo::Frame source, target;
    eval::Residual error;
};

/// Return one residual per original subject. Translation uses meters and
/// orientation uses the shortest angular distance in radians.
[[nodiscard]] std::vector<PoseError>
rigid(const Roster &roster, std::span<const Transform> subjects, data::Limits limits = {});

} // namespace didpix::apps::evaluator
