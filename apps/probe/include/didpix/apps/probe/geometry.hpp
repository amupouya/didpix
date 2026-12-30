#pragma once

/// @file
/// @brief Resolve rounded spatial hypotheses in pixel-edge coordinates.

#include <didpix/img/warp.hpp>
#include <didpix/geo/maps.hpp>

namespace didpix::apps::probe {

enum class Mode { stretch, letterbox, center };

struct Geometry {
    Mode mode;
    geo::Extent2 source, output, resized;
    /// Signed placement of the resized image. Negative offsets indicate cropping.
    int x, y;
    geo::Map2 map;
};

[[nodiscard]] Geometry geometry(geo::Extent2 source, geo::Extent2 output, Mode mode);
/// Render an RGB8 hypothesis. The unobserved constant border is fitted separately.
[[nodiscard]] tensor::Tensor render(img::View source, geo::Extent2 output, Mode mode,
                                    img::Sample kernel = img::Sample::linear,
                                    size_t limit = 128u << 20, std::stop_token stop = {});

} // namespace didpix::apps::probe
