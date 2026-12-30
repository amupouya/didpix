#pragma once

/// @file
/// @brief Probe depth units, projection conventions, point features and voxel ordering.

#include <didpix/apps/probe/capture.hpp>
#include <didpix/geo/camera.hpp>
#include <didpix/geo/grid.hpp>

namespace didpix::apps::probe {

/// Match positive depth pairs. Paired zero is invalid-depth background.
/// Conflicting measurements or a single distinct distance leave scale unknown.
[[nodiscard]] std::optional<double> depth_scale(std::span<const double> source,
                                                std::span<const double> observed,
                                                double relative = 1e-5, std::stop_token stop = {});

struct Landmark {
    geo::Point3 point;
    geo::Point2 pixel;
};

struct Projection {
    bool flip_y;
    double shift;
};

/// Test image Y direction and simultaneous half-pixel origin offsets.
[[nodiscard]] std::vector<Projection> projections(const geo::Camera &camera, double height,
                                                  std::span<const Landmark> pairs,
                                                  double tolerance = 1e-5,
                                                  std::stop_token stop = {});
/// Matching source columns per captured column. Preserve aliases and duplicates.
[[nodiscard]] std::vector<std::vector<size_t>> features(Capture source, Capture actual,
                                                        tensor::Tolerance tolerance = {},
                                                        size_t limit = 64,
                                                        std::stop_token stop = {});

struct Voxel {
    geo::Point3 point;
    uint64_t index;
};

struct Indexing {
    std::array<int, 3> fastest_first;
    unsigned base;
};

/// Test all six axis orders under zero- and one-based indexing.
[[nodiscard]] std::vector<Indexing> indexing(const geo::Grid3 &grid, std::span<const Voxel> pairs,
                                             std::stop_token stop = {});

} // namespace didpix::apps::probe
