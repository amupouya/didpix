#pragma once

/// @file
/// @brief Landmark accuracy and rigid pose residuals with declared units and visibility.

#include <didpix/eval/metric.hpp>
#include <didpix/geo/coords.hpp>
#include <didpix/geo/frames.hpp>

namespace didpix::eval {
enum class Visibility { visible, occluded, unknown };

template <class P>
struct Joint {
    Id id;
    P truth;
    std::optional<P> predicted;
    Visibility visibility = Visibility::visible;
};

struct JointReport {
    size_t eligible, paired;
    bool include_occluded;
    double tolerance;
    Metric coverage, mean_distance, pck;
    std::optional<Id> worst;
};

/// Unknown landmarks are excluded. Missing eligible predictions fail PCK
/// and never enter the mean paired error. Equality passes the distance gate.
[[nodiscard]] JointReport landmarks(std::span<const Joint<geo::Point2>> points,
                                    double tolerance_pixels, bool include_occluded = false);

/// Coordinates share one physical frame. Return distances in meters.
struct SpatialJoints {
    geo::Frame frame;
    JointReport report;
};

[[nodiscard]] SpatialJoints landmarks(std::span<const Joint<geo::Point3>> points, geo::Frame frame,
                                      double tolerance_m, bool include_occluded = false);

struct Residual {
    double meters, radians;
};

/// Both poses must transform between the same two coordinate frames.
[[nodiscard]] Residual residual(const geo::Pose &predicted, const geo::Pose &reference);
} // namespace didpix::eval
