#pragma once

#include "polys_backend.hpp"

namespace didpix::geo::poly_detail {

// Both explicit and implicit ring closure are valid here. Count the closing vertex only once
// when iterating edges.
inline std::span<const Point2> vertices(std::span<const Point2> ring) {
    if (ring.size() > 1 && ring.front() == ring.back()) {
        return ring.first(ring.size() - 1);
    }
    return ring;
}

void check_ring(std::span<const Point2> ring);
Winding direction(std::span<const Point2> open_ring);
double filled_area(PolyView input);

} // namespace didpix::geo::poly_detail
