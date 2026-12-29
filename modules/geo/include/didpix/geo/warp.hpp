#pragma once

/// @file
/// @brief Geometry transformations with explicit clipping and source correspondence.

#include <didpix/geo/boxes.hpp>
#include <didpix/geo/coords.hpp>
#include <didpix/geo/cuboids.hpp>
#include <didpix/geo/frames.hpp>
#include <didpix/geo/maps.hpp>
#include <didpix/geo/obb.hpp>
#include <didpix/geo/paths.hpp>
#include <didpix/geo/polys.hpp>

namespace didpix::geo {

/// A homography maps a rectangle to a quadrilateral. Preserve corner order,
/// including reflections. The axis-aligned envelope can contain additional area.
struct WarpedBox {
    Quad vertices;
    XYXY envelope;
    bool axis_aligned;
};

/// A connected edge touching or crossing the projective horizon throws
/// domain_error. Invalid geometry throws invalid_argument. Never fit a box implicitly.
[[nodiscard]] WarpedBox warp(const Map2 &map, XYXY box);

/// Preserve all four corners of an oriented box under a projective map.
[[nodiscard]] WarpedBox warp(const Map2 &map, OBB box);

/// Batches keep the original row index, including rows outside an image.
/// Output spans must be disjoint and aligned. Discard output following a failure.
void warp(const Map2 &map, std::span<const XYXY> boxes, std::span<WarpedBox> output);

/// Map oriented boxes in input order, retaining the original corner correspondence.
void warp(const Map2 &map, std::span<const OBB> boxes, std::span<WarpedBox> output);

/// Visible region after clipping in destination space. Fraction is relative
/// to the full mapped area. Empty input has no defined fraction.
struct VisibleRegion {
    Polys pieces;
    std::optional<double> fraction;
};

/// Supply the unchanged result of warp so the envelope matches its vertices.
[[nodiscard]] VisibleRegion clip(const WarpedBox &box, XYXY window);

/// One output per input object, including fully removed objects.
void warp_clip(const Map2 &map, std::span<const XYXY> boxes, XYXY window,
               std::span<VisibleRegion> output);

/// Clip transformed oriented boxes and report each visible fraction independently.
void warp_clip(const Map2 &map, std::span<const OBB> boxes, XYXY window,
               std::span<VisibleRegion> output);

/// Preserve component, ring and vertex order. Disconnected components may
/// lie on opposite sides of the horizon. No implicit topology repair.
[[nodiscard]] Polys warp(const Map2 &map, PolyView input);

/// Map and clip polygon components together with their holes.
[[nodiscard]] VisibleRegion warp_clip(const Map2 &map, PolyView input, XYXY window);

/// Retain one result per input polygon set, including fully clipped sets.
void warp_clip(const Map2 &map, std::span<const Polys> objects, XYXY window,
               std::span<VisibleRegion> output);

/// Map each present vertex. Absent slots are zeroed and still require the
/// original mask. A missing vertex breaks connectivity.
void warp_path(const Map2 &map, std::span<const Point2> input, std::span<Point2> output,
               Presence mask = {});

/// One slot per source vertex. Clipped coordinates are in destination space,
/// while t0 and t1 refer to the original source edge, even under perspective.
void warp_clip(const Map2 &map, std::span<const Point2> path, XYXY window,
               std::span<PathClip<Point2>> output, Presence mask = {});

/// Transfer the complete solid between frame conventions. Under a handedness
/// change local Z reverses to maintain a proper rotation of the same volume.
[[nodiscard]] Cuboid warp(const Pose &pose, const Cuboid &box);

/// Map each oriented box with the same change of frame.
void warp(const Pose &pose, std::span<const Cuboid> input, std::span<Cuboid> output);

/// Transform both endpoints as positions, including translation.
[[nodiscard]] Segment3 warp(const Pose &pose, Segment3 segment);

} // namespace didpix::geo
