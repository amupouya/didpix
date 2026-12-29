#include <didpix/apps/annotator/view.hpp>
#include <cmath>
#include <algorithm>
#include <stdexcept>

namespace didpix::apps::annotator {

namespace {

geo::Point2 checked(geo::Point2 p) {
    if (!std::isfinite(p.x) || !std::isfinite(p.y)) {
        throw std::invalid_argument("Nonfinite view position");
    }
    return p;
}

} // namespace

View::View(double zoom, geo::Point2 origin) : zoom_(zoom), origin_(checked(origin)) {
    if (!(zoom > 0) || !std::isfinite(zoom)) {
        throw std::invalid_argument("Invalid zoom");
    }
}

geo::Point2 View::source(geo::Point2 p) const {
    return checked({(p.x - origin_.x) / zoom_, (p.y - origin_.y) / zoom_});
}

geo::Point2 View::screen(geo::Point2 p) const {
    return checked({origin_.x + p.x * zoom_, origin_.y + p.y * zoom_});
}

View View::zoom_at(geo::Point2 cursor, double zoom) const {
    auto p = source(cursor);
    return View(zoom, {cursor.x - zoom * p.x, cursor.y - zoom * p.y});
}

View View::pan(geo::Vec2 delta) const {
    return View(zoom_, {origin_.x + delta.x, origin_.y + delta.y});
}

double View::radius(double pixels) const {
    if (!(pixels >= 0) || !std::isfinite(pixels / zoom_)) {
        throw std::invalid_argument("Invalid handle radius");
    }
    return pixels / zoom_;
}

View View::fit(geo::Point2 a, geo::Point2 b, geo::Extent2 v) {
    if (!(b.x > a.x && b.y > a.y)) {
        throw std::invalid_argument("Empty fit bounds");
    }
    double z = std::min(v.width / (b.x - a.x), v.height / (b.y - a.y));
    return View(z, {(v.width - z * (a.x + b.x)) / 2, (v.height - z * (a.y + b.y)) / 2});
}

Drag Drag::begin(const View &view, geo::Point2 cursor) {
    return {view.source(cursor)};
}

geo::Vec2 Drag::delta(const View &view, geo::Point2 cursor) const {
    auto end = view.source(cursor);
    auto d = checked({end.x - start.x, end.y - start.y});
    return {d.x, d.y};
}

} // namespace didpix::apps::annotator
