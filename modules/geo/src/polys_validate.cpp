#include "polys_ops.hpp"
#include <didpix/geo/coords.hpp>

#include <limits>

namespace didpix::geo {

namespace poly_detail {
namespace {

unsigned count(std::size_t n) {
    if (n > std::numeric_limits<unsigned>::max()) {
        throw std::length_error("Too many polygon elements");
    }
    return static_cast<unsigned>(n);
}

PolyCheck inspect(std::span<const Point2> ring) {
    const auto v = vertices(ring);
    if (v.size() < 3) {
        return {PolyIssue::too_short, {}, "A ring needs at least three vertices"};
    }
    Point2 previous = v.back();
    for (auto p : v) {
        if (!finite(p)) {
            return {PolyIssue::nonfinite, p, "Nonfinite vertex"};
        }
        if (p == previous) {
            return {PolyIssue::duplicate_vertex, p, "Consecutive duplicate vertices"};
        }
        previous = p;
    }
    return {};
}

Geometry boundary(Handle ctx, std::span<const Point2> ring, std::vector<double> &buffer) {
    const auto v = vertices(ring);
    if (v.size() >= std::numeric_limits<unsigned>::max() || v.size() >= buffer.max_size() / 2) {
        throw std::length_error("Too many ring vertices");
    }
    const auto size = count(v.size() + 1);
    // Marshal the entire ring in one call. Reuse storage between boundaries.
    buffer.clear();
    buffer.reserve(2 * (v.size() + 1));
    for (auto p : v) {
        buffer.push_back(p.x);
        buffer.push_back(p.y);
    }
    buffer.push_back(v.front().x);
    buffer.push_back(v.front().y);
    auto *seq = GEOSCoordSeq_copyFromBuffer_r(ctx, buffer.data(), size, 0, 0);
    if (!seq) {
        throw std::runtime_error("Failed to create polygon coordinates");
    }
    return own(ctx, GEOSGeom_createLinearRing_r(ctx, seq));
}

// Keep child ownership until every child has been constructed. GEOS consumes
// the children, including on construction errors, but never owns the pointer array.
std::vector<GEOSGeometry *> release(std::vector<Geometry> &children) {
    std::vector<GEOSGeometry *> raw;
    raw.reserve(children.size());
    for (auto &child : children) {
        raw.push_back(child.release());
    }
    return raw;
}

Geometry build(Handle ctx, PolyView input) {
    if (input.empty()) {
        return own(ctx, GEOSGeom_createEmptyPolygon_r(ctx));
    }
    const auto parts = count(input.size());
    std::vector<double> buffer;
    std::vector<Geometry> polygons;
    polygons.reserve(parts);
    std::vector<Geometry> holes;
    for (const auto &part : input) {
        auto shell = boundary(ctx, part.shell, buffer);
        const auto n = count(part.holes.size());
        holes.clear();
        holes.reserve(n);
        for (const auto &hole : part.holes) {
            holes.push_back(boundary(ctx, hole, buffer));
        }
        auto raw = release(holes);
        polygons.push_back(own(ctx, GEOSGeom_createPolygon_r(ctx, shell.release(), raw.data(), n)));
    }
    if (parts == 1) {
        return std::move(polygons.front());
    }
    auto raw = release(polygons);
    return own(ctx, GEOSGeom_createCollection_r(ctx, GEOS_MULTIPOLYGON, raw.data(), parts));
}

PolyCheck topology(Handle ctx, const GEOSGeometry *geometry) {
    char *message = nullptr;
    GEOSGeometry *where = nullptr;
    const auto status = GEOSisValidDetail_r(ctx, geometry, 0, &message, &where);
    Geometry location{where, Destroy{ctx}};
    const auto free_message = [ctx](char *p) { GEOSFree_r(ctx, p); };
    std::unique_ptr<char, decltype(free_message)> reason{message, free_message};
    if (predicate(status)) {
        return {};
    }
    PolyCheck error{
        PolyIssue::invalid_topology, {}, message ? message : "Invalid polygon topology"};
    Point2 p{};
    if (where && GEOSGeomGetX_r(ctx, where, &p.x) && GEOSGeomGetY_r(ctx, where, &p.y)) {
        error.location = p;
    }
    return error;
}

PolyCheck structure(PolyView input) {
    for (const auto &part : input) {
        if (auto issue = inspect(part.shell); issue.issue != PolyIssue::none) {
            return issue;
        }
        for (const auto &ring : part.holes) {
            if (auto issue = inspect(ring); issue.issue != PolyIssue::none) {
                return issue;
            }
        }
    }
    return {};
}

void require_valid(const PolyCheck &result) {
    if (result.issue != PolyIssue::none) {
        throw std::invalid_argument(result.reason);
    }
}

} // namespace

Geometry checked(Handle ctx, PolyView input) {
    require_valid(structure(input));
    auto geometry = build(ctx, input);
    require_valid(topology(ctx, geometry.get()));
    return geometry;
}

void check_ring(std::span<const Point2> ring) {
    require_valid(inspect(ring));
    const auto ctx = context();
    std::vector<double> buffer;
    auto shell = boundary(ctx.get(), ring, buffer);
    auto polygon = own(ctx.get(), GEOSGeom_createPolygon_r(ctx.get(), shell.release(), nullptr, 0));
    require_valid(topology(ctx.get(), polygon.get()));
}

} // namespace poly_detail

PolyCheck validate(PolyView input) {
    using namespace poly_detail;
    if (auto issue = structure(input); issue.issue != PolyIssue::none) {
        return issue;
    }
    const auto ctx = context();
    const auto geometry = build(ctx.get(), input);
    return topology(ctx.get(), geometry.get());
}

} // namespace didpix::geo
