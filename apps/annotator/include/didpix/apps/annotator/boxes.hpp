#pragma once

/// @file
/// @brief Move or resize boxes using source-space deltas and local handle axes.

#include <didpix/geo/obb.hpp>

namespace didpix::apps::annotator {

/// Each sign selects the low (-1) or high (+1) edge. Zero leaves an axis
/// untouched. Two zeroes translate the entire box, including keyboard nudges.
struct Handle {
    int x = 0, y = 0;
};

[[nodiscard]] geo::XYXY box(geo::Point2 start, geo::Point2 end);
/// Crossing the opposite edge is rejected. No implicit clipping or rounding.
[[nodiscard]] geo::XYXY drag(geo::XYXY value, geo::Vec2 delta, Handle handle = {});
[[nodiscard]] geo::OBB drag(geo::OBB value, geo::Vec2 delta, Handle handle = {});
/// Rotate about the center, preserving the authored width and height axes.
[[nodiscard]] geo::OBB turn(geo::OBB value, double radians);

} // namespace didpix::apps::annotator
