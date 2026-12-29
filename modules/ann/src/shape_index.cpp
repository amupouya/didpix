#include <didpix/ann/shape.hpp>
#include <didpix/geo/paths.hpp>
#include <didpix/mask/measure.hpp>
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace didpix::ann {

std::optional<geo::XYXY> bounds(const Geometry &geometry) {
    if (auto box = std::get_if<geo::XYXY>(&geometry)) {
        if (geo::validate(*box).issue != geo::BoxIssue::none) {
            throw std::invalid_argument("Invalid box");
        }
        return *box;
    }
    if (auto box = std::get_if<geo::OBB>(&geometry)) {
        return geo::bounds(*box);
    }
    if (auto p = std::get_if<geo::Polys>(&geometry)) {
        return geo::measure(*p).bounds;
    }
    if (auto r = std::get_if<Region>(&geometry)) {
        if (r->kind == MaskKind::volume) {
            return {};
        }
        auto w = mask::measure(r->cells).bounds;
        if (!w) {
            return {};
        }
        return geo::XYXY{double(w->begin.x), double(w->begin.y), double(w->end.x),
                         double(w->end.y)};
    }
    std::optional<geo::XYXY> box;
    auto add = [&](geo::Point2 p) {
        if (!std::isfinite(p.x) || !std::isfinite(p.y)) {
            throw std::invalid_argument("Nonfinite point");
        }
        if (!box) {
            box = geo::XYXY{p.x, p.y, p.x, p.y};
        }
        box->x1 = std::min(box->x1, p.x);
        box->x2 = std::max(box->x2, p.x);
        box->y1 = std::min(box->y1, p.y);
        box->y2 = std::max(box->y2, p.y);
    };
    if (auto path = std::get_if<Line>(&geometry)) {
        if (path->size() < 2) {
            throw std::invalid_argument("Insufficient line vertices");
        }
        for (auto point : *path) {
            add(point);
        }
    }
    if (auto joints = std::get_if<Joints2>(&geometry)) {
        for (const auto &joint : *joints) {
            add(joint.point);
        }
    }
    return box;
}

namespace {

bool exact(const Geometry &geometry, geo::Point2 p, double tolerance) {
    if (auto b = std::get_if<geo::XYXY>(&geometry)) {
        return geo::contains(*b, p.x, p.y);
    }
    if (auto b = std::get_if<geo::OBB>(&geometry)) {
        return geo::covers(*b, p);
    }
    if (auto polys = std::get_if<geo::Polys>(&geometry)) {
        return geo::covers(*polys, p);
    }
    if (auto path = std::get_if<Line>(&geometry)) {
        return geo::nearest_on_path(p, *path)->distance <= tolerance;
    }
    if (auto joints = std::get_if<Joints2>(&geometry)) {
        return std::ranges::any_of(
            *joints, [&](const auto &j) { return geo::distance(j.point, p) <= tolerance; });
    }
    const auto &r = std::get<Region>(geometry).cells;
    return p.x >= 0 && p.y >= 0 && p.x < r.shape().width && p.y < r.shape().height &&
           r.occupied({static_cast<std::uint32_t>(p.x), static_cast<std::uint32_t>(p.y)});
}

} // namespace

ShapeIndex::ShapeIndex(std::span<const Attachment> items) : items_(items) {
    index_.reserve(items.size());
    for (std::size_t i = 0; i < items.size(); ++i) {
        if (items[i].space != items.front().space || items[i].space.kind == SpaceKind::physical) {
            throw std::invalid_argument("Expected a single planar space");
        }
        auto b = bounds(items[i].geometry);
        if (b) {
            index_.push_back({*b, i, b->x2});
        } else if (!std::holds_alternative<Region>(items[i].geometry)) {
            throw std::invalid_argument("Missing planar bounds");
        }
    }
    std::ranges::sort(index_, {}, [](const Entry &e) { return e.box.x1; });
    // Prefix maxima let a backward scan stop even with nested rectangles.
    for (std::size_t i = 1; i < index_.size(); ++i) {
        index_[i].right = std::max(index_[i].right, index_[i - 1].right);
    }
}

std::vector<std::size_t> ShapeIndex::hit(geo::Point2 p, double t, std::size_t candidates,
                                         std::size_t limit, const std::stop_token &stop) const {
    if (!std::isfinite(p.x) || !std::isfinite(p.y) || !std::isfinite(t) || t < 0) {
        throw std::invalid_argument("Invalid hit query");
    }
    std::vector<std::size_t> out;
    auto it =
        std::ranges::upper_bound(index_, p.x + t, {}, [](const Entry &e) { return e.box.x1; });
    while (it != index_.begin()) {
        const auto &e = *--it;
        if (e.right < p.x - t) {
            break;
        }
        if (stop.stop_requested()) {
            throw std::runtime_error("Hit query cancelled");
        }
        if (!candidates) {
            throw std::length_error("Hit candidate limit exceeded");
        }
        --candidates;
        if (e.box.x2 < p.x - t || e.box.y1 > p.y + t || e.box.y2 < p.y - t) {
            continue;
        }
        if (exact(items_[e.row].geometry, p, t)) {
            if (out.size() == limit) {
                throw std::length_error("Hit limit exceeded");
            }
            out.push_back(e.row);
        }
    }
    std::ranges::sort(out);
    return out;
}

} // namespace didpix::ann
