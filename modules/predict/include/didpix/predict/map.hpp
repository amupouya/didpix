#pragma once

/// @file
/// @brief Restore supported predictions to source coordinates through each recorded crop.

#include <didpix/predict/detect.hpp>
#include <didpix/pipe/map.hpp>
#include <didpix/geo/polys.hpp>

namespace didpix::predict {
/// Axis-aligned results retain a compact representation. For other regions
/// bounds is only a spatial index key. The polygon carries the exact outline.
struct Region {
    pipe::Origin origin;
    uint64_t tile;
    size_t row;
    Score score;
    geo::XYXY bounds;
    geo::Polys outline = {};
};

/// Discard predictions wholly outside real support. Keep the model row
/// for gathering masks, landmarks and provenance after suppression.
[[nodiscard]] std::vector<Region> restore(const pipe::Path &path, uint64_t tile,
                                          std::span<const Detection> predictions,
                                          std::stop_token stop = {});
} // namespace didpix::predict
