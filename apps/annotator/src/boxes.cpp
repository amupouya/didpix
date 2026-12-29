#include <didpix/apps/annotator/boxes.hpp>
#include <algorithm>
#include <cmath>
#include <numbers>
#include <stdexcept>

namespace didpix::apps::annotator {

namespace {

void check(Handle h, geo::Vec2 d) {
    if (h.x < -1 || h.x > 1 || h.y < -1 || h.y > 1 || !std::isfinite(d.x) || !std::isfinite(d.y)) {
        throw std::invalid_argument("Invalid box drag");
    }
}

geo::XYXY valid(geo::XYXY b) {
    if (geo::validate(b).issue != geo::BoxIssue::none) {
        throw std::invalid_argument("Invalid box");
    }
    return b;
}

geo::OBB valid(geo::OBB b) {
    if (geo::validate(b) != geo::BoxIssue::none) {
        throw std::invalid_argument("Invalid rotated box");
    }
    return b;
}

} // namespace

geo::XYXY box(geo::Point2 a, geo::Point2 b) {
    check({}, {b.x, b.y});
    return valid(
        geo::XYXY{std::min(a.x, b.x), std::min(a.y, b.y), std::max(a.x, b.x), std::max(a.y, b.y)});
}

geo::XYXY drag(geo::XYXY b, geo::Vec2 d, Handle h) {
    valid(b);
    check(h, d);
    bool move = !h.x && !h.y;
    if (move || h.x < 0) {
        b.x1 += d.x;
    }
    if (move || h.x > 0) {
        b.x2 += d.x;
    }
    if (move || h.y < 0) {
        b.y1 += d.y;
    }
    if (move || h.y > 0) {
        b.y2 += d.y;
    }
    return valid(b);
}

geo::OBB drag(geo::OBB b, geo::Vec2 d, Handle h) {
    valid(b);
    check(h, d);
    if (!h.x && !h.y) {
        return valid(geo::OBB{b.cx + d.x, b.cy + d.y, b.w, b.h, b.angle});
    }
    // Resolve the drag along the authored axes. Moving the center by half
    // the projected displacement keeps the opposite handle stationary.
    double c = std::cos(b.angle), s = std::sin(b.angle);
    double x = h.x ? c * d.x + s * d.y : 0, y = h.y ? c * d.y - s * d.x : 0;
    b.cx += (c * x - s * y) / 2;
    b.cy += (s * x + c * y) / 2;
    b.w += h.x * x;
    b.h += h.y * y;
    return valid(b);
}

geo::OBB turn(geo::OBB b, double radians) {
    valid(b);
    b.angle = std::remainder(b.angle + radians, 2 * std::numbers::pi);
    return valid(b);
}

} // namespace didpix::apps::annotator
