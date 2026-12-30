#pragma once

/// @file
/// @brief Inspect synchronized sensor evidence while preserving authored visibility.

#include <didpix/ann/visibility.hpp>
#include <didpix/scene/calib.hpp>

namespace didpix::apps::review {

/// Correspondence supplied by the host. A missing measurement is unknown.
/// Source coordinates use the frame of the supplied alignment.
struct Observation {
    ann::Observation view;
    std::optional<geo::Point3> point = {};
    std::optional<geo::Point2> pixel = {};
    std::optional<double> depth_m = {};
    std::optional<scene::Time> previous = {};
    std::optional<ann::ClassId> label = {}, peer_label = {};
};

struct Tolerance {
    double pixels = 2, meters = .1;
    std::uint64_t gap_ns = 1000000000;
};

struct Residual {
    ann::ViewKey key;
    ann::Display display;
    scene::Id source_calibration, camera_calibration;
    std::optional<double> pixels = {}, meters = {};
    bool reprojection = false, depth = false, visibility = false, gap = false, category = false;
};

/// One camera, segment and calibration pair per batch. Positive metric
/// residual means the observed depth is farther than the projected point.
/// A projected point inside the frame cannot disprove human occlusion.
void spatial(const scene::Optics &camera, const scene::Alignment &alignment,
             std::span<const Observation> input, std::span<Residual> output,
             Tolerance tolerance = {}, std::stop_token stop = {});

} // namespace didpix::apps::review
