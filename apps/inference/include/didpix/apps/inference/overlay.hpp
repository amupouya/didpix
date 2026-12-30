#pragma once

/// @file
/// @brief Build bounded vector overlays in source pixel-edge coordinates.

#include <didpix/apps/inference/tune.hpp>

namespace didpix::apps::inference {

struct Vertex {
    double x, y;
    bool operator==(const Vertex &) const = default;
};

struct Contour {
    size_t first, count;
    bool hole;
};

struct Mark {
    size_t index, first, count;
    predict::Score score;
    uint64_t tile;
    size_t row;
};

/// Each mark references closed contours. The host chooses text, colors and zoom.
struct Overlay {
    Key key;
    std::vector<Mark> marks;
    std::vector<Contour> contours;
    std::vector<Vertex> vertices;
};

[[nodiscard]] Overlay overlay(Key key, std::span<const predict::Region> rows,
                              std::span<const size_t> selected, size_t max_vertices = 1u << 20,
                              std::stop_token stop = {});

} // namespace didpix::apps::inference
