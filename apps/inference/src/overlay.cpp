#include <didpix/apps/inference/overlay.hpp>
#include <cmath>
#include <algorithm>

namespace didpix::apps::inference {

Overlay overlay(Key key, std::span<const predict::Region> rows, std::span<const size_t> selected,
                size_t limit, std::stop_token stop) {
    Overlay out{key, {}, {}, {}};
    // A box contributes four vertices. Complex outlines can still grow
    // these buffers within the public vertex limit.
    const auto count = std::min(selected.size(), limit / 4);
    out.marks.reserve(count);
    out.contours.reserve(count);
    out.vertices.reserve(count * 4);
    auto append = [&](const auto &points, bool hole) {
        if (points.size() < 3) {
            throw std::invalid_argument("Incomplete overlay contour");
        }
        if (points.size() > limit - out.vertices.size()) {
            throw std::length_error("Overlay vertex limit");
        }
        out.contours.push_back({out.vertices.size(), points.size(), hole});
        for (auto point : points) {
            if (stop.stop_requested()) {
                throw std::runtime_error("Overlay cancelled");
            }
            if (!std::isfinite(point.x) || !std::isfinite(point.y)) {
                throw std::invalid_argument("Invalid overlay point");
            }
            out.vertices.push_back({point.x, point.y});
        }
    };
    for (auto i : selected) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Overlay cancelled");
        }
        if (i >= rows.size()) {
            throw std::out_of_range("Unknown overlay index");
        }
        const auto &r = rows[i];
        if (r.origin.source != key.source || r.origin.revision != key.revision) {
            throw std::invalid_argument("Stale overlay source");
        }
        const auto first = out.contours.size();
        if (r.outline.empty()) {
            const auto [x, y, right, bottom] = r.bounds;
            if (!(x < right && y < bottom)) {
                throw std::invalid_argument("Invalid overlay bounds");
            }
            append(std::array<Vertex, 4>{{{x, y}, {right, y}, {right, bottom}, {x, bottom}}},
                   false);
        } else {
            for (const auto &polygon : r.outline) {
                append(polygon.shell, false);
                for (const auto &hole : polygon.holes) {
                    append(hole, true);
                }
            }
        }
        out.marks.push_back({i, first, out.contours.size() - first, r.score, r.tile, r.row});
    }
    return out;
}

} // namespace didpix::apps::inference
