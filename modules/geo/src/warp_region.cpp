#include "warp_map.hpp"
#include <didpix/buf/access.hpp>
#include <algorithm>

namespace didpix::geo {

namespace {

Quad rectangle(XYXY b) {
    return {{{b.x1, b.y1}, {b.x2, b.y1}, {b.x2, b.y2}, {b.x1, b.y2}}};
}

WarpedBox transform(const Map2 &map, Quad q) {
    int side = 0;
    for (auto &p : q) {
        p = warp_detail::vertex(map, p, side);
    }
    const auto bounds = extrema(std::span<const Point2>(q)).value();
    XYXY envelope{bounds.x.min, bounds.y.min, bounds.x.max, bounds.y.max};
    bool aligned = true;
    for (unsigned i = 0; i < 4; ++i) {
        auto a = q[i], b = q[(i + 1) % 4];
        if (a == b) {
            throw std::range_error("Mapped edge collapsed");
        }
        aligned &= a.x == b.x || a.y == b.y;
        auto u = b - a, v = q[(i + 2) % 4] - b;
        if (cross(u, v) == 0) {
            throw std::range_error("Mapped corners lost precision");
        }
    }
    return {q, envelope, aligned};
}

VisibleRegion cut(PolyView mapped, XYXY window) {
    const auto original = area(mapped);
    auto pieces = clip(mapped, window);
    if (!original) {
        return {std::move(pieces), std::nullopt};
    }
    const auto fraction = pieces.empty() ? 0. : std::min(1., area(pieces) / original);
    return {std::move(pieces), fraction};
}

template <class T>
void batch(const Map2 &map, std::span<const T> boxes, std::span<WarpedBox> out) {
    buf::check_batch(boxes, out);
    for (std::size_t i = 0; i < boxes.size(); ++i) {
        out[i] = warp(map, boxes[i]);
    }
}

template <class T>
void crop_boxes(const Map2 &map, std::span<const T> boxes, XYXY window,
                std::span<VisibleRegion> out) {
    buf::check_batch(boxes, out);
    warp_detail::check(window);
    for (std::size_t i = 0; i < boxes.size(); ++i) {
        out[i] = clip(warp(map, boxes[i]), window);
    }
}

Polys mapped_region(const Map2 &map, PolyView input) {
    if (validate(input).issue != PolyIssue::none) {
        throw std::invalid_argument("Invalid source region");
    }
    Polys out;
    out.reserve(input.size());
    for (const auto &part : input) {
        int side = 0;
        auto ring = [&](const Ring &source) {
            Ring result;
            result.reserve(source.size());
            for (auto p : source) {
                result.push_back(warp_detail::vertex(map, p, side));
            }
            return result;
        };
        auto &next = out.emplace_back();
        next.shell = ring(part.shell);
        next.holes.reserve(part.holes.size());
        for (const auto &hole : part.holes) {
            next.holes.push_back(ring(hole));
        }
    }
    return out;
}

} // namespace

WarpedBox warp(const Map2 &map, XYXY b) {
    warp_detail::check(b);
    return transform(map, rectangle(b));
}

WarpedBox warp(const Map2 &map, OBB b) {
    return transform(map, corners(b));
}

void warp(const Map2 &map, std::span<const XYXY> b, std::span<WarpedBox> out) {
    batch(map, b, out);
}

void warp(const Map2 &map, std::span<const OBB> b, std::span<WarpedBox> out) {
    batch(map, b, out);
}

VisibleRegion clip(const WarpedBox &b, XYXY window) {
    // Crops, flips and axis-aligned resizes use interval arithmetic.
    if (b.axis_aligned) {
        const auto result = clip(b.envelope, window);
        if (!result.box) {
            return {{}, 0};
        }
        const auto q = rectangle(*result.box);
        VisibleRegion region{{}, result.visibility};
        region.pieces.emplace_back().shell.assign(q.begin(), q.end());
        return region;
    }
    // A window can reject or retain the entire quadrilateral from its
    // envelope alone. Only a partial overlap needs polygon overlay.
    if (!intersection(b.envelope, window)) {
        return {{}, 0};
    }
    Polygon polygon{Ring(b.vertices.begin(), b.vertices.end()), {}};
    if (contains(window, b.envelope)) {
        VisibleRegion result{{}, 1};
        result.pieces.push_back(std::move(polygon));
        return result;
    }
    return cut({&polygon, 1}, window);
}

void warp_clip(const Map2 &map, std::span<const XYXY> boxes, XYXY w, std::span<VisibleRegion> out) {
    crop_boxes(map, boxes, w, out);
}

void warp_clip(const Map2 &map, std::span<const OBB> boxes, XYXY w, std::span<VisibleRegion> out) {
    crop_boxes(map, boxes, w, out);
}

Polys warp(const Map2 &map, PolyView input) {
    auto out = mapped_region(map, input);
    if (validate(out).issue != PolyIssue::none) {
        throw std::range_error("Mapped region lost topology");
    }
    return out;
}

VisibleRegion warp_clip(const Map2 &map, PolyView input, XYXY w) {
    return cut(mapped_region(map, input), w);
}

void warp_clip(const Map2 &map, std::span<const Polys> objects, XYXY w,
               std::span<VisibleRegion> out) {
    buf::check_batch(objects, out);
    warp_detail::check(w);
    for (std::size_t i = 0; i < objects.size(); ++i) {
        out[i] = warp_clip(map, objects[i], w);
    }
}

} // namespace didpix::geo
