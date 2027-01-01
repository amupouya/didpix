#pragma once

#include <didpix/geo/polys.hpp>
#include <optional>
#include <stop_token>

namespace didpix::raster::detail {

struct Loss {
    double missing, added;
};

// Valid polygons and axis-aligned contours only. An indeterminate ordering
// or excessive sweep work requests the general polygon overlay.
std::optional<Loss> sweep(geo::PolyView visible, geo::PolyView observed,
                          const std::stop_token &stop);

} // namespace didpix::raster::detail
