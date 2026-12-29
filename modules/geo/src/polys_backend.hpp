#pragma once

#include <didpix/geo/polys.hpp>
#include <geos_c.h>

#include <memory>
#include <stdexcept>

namespace didpix::geo::poly_detail {

using Handle = GEOSContextHandle_t;

// A reentrant context outlives every geometry created within the operation.
using Context = std::unique_ptr<GEOSContextHandle_HS, decltype(&GEOS_finish_r)>;

inline Context context() {
    Context ctx{GEOS_init_r(), GEOS_finish_r};
    if (!ctx) {
        throw std::bad_alloc();
    }
    return ctx;
}

struct Destroy {
    Handle ctx;

    void operator()(GEOSGeometry *p) const { GEOSGeom_destroy_r(ctx, p); }
};

using Geometry = std::unique_ptr<GEOSGeometry, Destroy>;

inline Geometry own(Handle ctx, GEOSGeometry *p) {
    if (!p) {
        throw std::runtime_error("Polygon geometry operation failed");
    }
    return Geometry{p, Destroy{ctx}};
}

inline bool predicate(char code) {
    if (code != 0 && code != 1) {
        throw std::runtime_error("Polygon predicate failed");
    }
    return code == 1;
}

// Shared bridge for validated polygons and the minimum-area rectangle backend.
Geometry checked(Handle ctx, PolyView input);

// A validated region with its known area. Score both general polygons and
// fixed-size convex regions without exporting intersection coordinates.
struct Region {
    Geometry geometry;
    double area;
};

PolyOverlap score(Handle ctx, const Region &a, const Region &b);

} // namespace didpix::geo::poly_detail
