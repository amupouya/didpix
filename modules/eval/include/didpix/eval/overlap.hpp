#pragma once

/// @file
/// @brief Detection similarities for image regions and calibrated 3D objects.

#include <didpix/eval/match.hpp>
#include <didpix/geo/boxes.hpp>
#include <didpix/geo/obb.hpp>
#include <didpix/geo/cuboids.hpp>
#include <didpix/geo/polys.hpp>

namespace didpix::eval {
/// Use overlap with the prediction as denominator for crowd references.
/// Other reference policies use intersection over union.
[[nodiscard]] double similarity(geo::XYXY prediction, geo::XYXY reference, Use use = Use::regular);
[[nodiscard]] double similarity(geo::OBB prediction, geo::OBB reference, Use use = Use::regular);
[[nodiscard]] double similarity(geo::PolyView prediction, geo::PolyView reference,
                                Use use = Use::regular);
enum class Projection { volume, bird_eye };

struct Solid {
    geo::Frame frame;
    geo::Cuboid box;
};

/// XY bird's-eye projection includes all corners, even for tilted boxes.
[[nodiscard]] double similarity(const Solid &prediction, const Solid &reference,
                                Projection projection, Use use = Use::regular);
} // namespace didpix::eval
