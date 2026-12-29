#pragma once

/// @file
/// @brief Link physical edits to calibrated views while preserving original element IDs.

#include <didpix/ann/edit.hpp>
#include <didpix/geo/cuboids.hpp>
#include <didpix/geo/camera.hpp>
#include <didpix/scene/calib.hpp>

namespace didpix::apps::annotator {

/// Resolve original point, face or vertex identities. Preview indices are
/// never substituted. The result uses canonical sorted, unique IDs.
[[nodiscard]] ann::Selection select(const ann::Elements &source, ann::Element kind,
                                    scene::Source view, std::span<const scene::Ref> selected,
                                    std::size_t limit);

/// A calibrated camera for one synchronized observation. An absent sample
/// or calibration leaves the projection unknown. Authored overrides survive.
struct Camera {
    ann::Observation observation;
    std::optional<scene::Alignment> alignment;
    std::optional<scene::Optics> optics;
};

struct Projection {
    ann::Observation observation;
    ann::Display display;
    std::optional<std::array<scene::Projection, 8>> corners;
};

/// Project a cuboid's center and all eight corners into each supplied view.
/// Center visibility is a hint, independent of the corner states.
[[nodiscard]] std::vector<Projection> project(const ann::Attachment &box,
                                              std::span<const Camera> views, std::size_t limit,
                                              std::stop_token stop = {});
/// Move the center of the physical cuboid to a camera pixel. Keep the
/// current axial depth unless a positive replacement in meters is supplied.
[[nodiscard]] geo::Cuboid reposition(const ann::Attachment &box, const Camera &camera,
                                     geo::Point2 pixel, std::optional<double> depth_m = {});
/// Resolve a 3D landmark or depth-aligned edit in the original frame.
[[nodiscard]] geo::Point3 lift(const Camera &camera, geo::Point2 pixel, double depth_m);

} // namespace didpix::apps::annotator
