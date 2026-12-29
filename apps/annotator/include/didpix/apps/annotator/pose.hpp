#pragma once

/// @file
/// @brief Author landmark positions and visibility with skeleton-aware reflection.

#include <didpix/ann/shape.hpp>
#include <didpix/ann/visibility.hpp>

namespace didpix::apps::annotator {

/// Invisible landmarks may retain an authored point or have no location.
/// Reflection carries the whole observation to its paired landmark ID.
struct Joint {
    ann::LandmarkId id;
    std::optional<geo::Point2> point;
    ann::Visibility visibility;
};

struct Pose {
    ann::Joints2 geometry;
    std::vector<Joint> observations;
    std::vector<ann::LandmarkId> missing;
};

/// Return skeleton order. Missing required locations stay visible to the
/// editor. A horizontal reflection uses the continuous source edge width.
[[nodiscard]] Pose pose(const ann::Skeleton &skeleton, std::span<const Joint> joints,
                        std::optional<double> mirror_width = {});

} // namespace didpix::apps::annotator
