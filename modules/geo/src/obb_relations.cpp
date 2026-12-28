#include "obb_ops.hpp"

#include <didpix/geo/pred.hpp>

#include <algorithm>

namespace didpix::geo {

namespace {

Location classify(const Quad &q, Point2 p) {
    require_finite(p);
    bool boundary = false;
    for (std::size_t i = 0; i < q.size(); ++i) {
        const int side = orientation(q[i], q[(i + 1) % q.size()], p);
        if (side < 0) {
            return Location::outside;
        }
        boundary |= side == 0;
    }
    return boundary ? Location::boundary : Location::inside;
}

Polygon polygon(OBB box) {
    const auto q = corners(box);
    return {Ring(q.begin(), q.end()), {}};
}

} // namespace

double area(OBB box) {
    obb_detail::require_valid(box);
    const double result = box.w * box.h;
    if (!std::isfinite(result) || result == 0) {
        throw std::range_error("Oriented box area is not representable");
    }
    return result;
}

XYXY obb_detail::extent(const Quad &q) {
    XYXY result{q[0].x, q[0].y, q[0].x, q[0].y};
    for (auto p : q) {
        result.x1 = std::min(result.x1, p.x);
        result.y1 = std::min(result.y1, p.y);
        result.x2 = std::max(result.x2, p.x);
        result.y2 = std::max(result.y2, p.y);
    }
    return result;
}

XYXY bounds(OBB box) {
    return obb_detail::extent(corners(box));
}

void bounds(std::span<const OBB> boxes, std::span<XYXY> output) {
    buf::check_batch(boxes, output);
    for (std::size_t i = 0; i < boxes.size(); ++i) {
        output[i] = bounds(boxes[i]);
    }
}

Location locate(OBB box, Point2 p) {
    return classify(corners(box), p);
}

void locate(OBB box, std::span<const Point2> points, std::span<Location> output) {
    buf::check_batch(points, output);
    const auto q = corners(box);
    for (std::size_t i = 0; i < points.size(); ++i) {
        output[i] = classify(q, points[i]);
    }
}

bool contains(OBB box, Point2 p) {
    return locate(box, p) == Location::inside;
}

bool covers(OBB box, Point2 p) {
    return locate(box, p) != Location::outside;
}

bool covers(OBB outer, OBB inner) {
    const auto q = corners(outer);
    // Convexity makes checking all vertices sufficient.
    for (const auto p : corners(inner)) {
        if (classify(q, p) == Location::outside) {
            return false;
        }
    }
    return true;
}

Polys intersection(OBB a, OBB b) {
    const auto left = polygon(a), right = polygon(b);
    return intersection({&left, 1}, {&right, 1});
}

Polys clip(OBB box, XYXY window) {
    const auto region = polygon(box);
    return clip({&region, 1}, window);
}

} // namespace didpix::geo
