#include "warp_map.hpp"
#include <didpix/buf/access.hpp>

namespace didpix::geo {

void warp_path(const Map2 &map, std::span<const Point2> input, std::span<Point2> out,
               Presence mask) {
    buf::check_batch(input, out);
    buf::disjoint(mask, out);
    check_presence(mask, input.size());
    int side = 0;
    for (std::size_t i = 0; i < input.size(); ++i) {
        if (!present(mask, i)) {
            out[i] = {};
            side = 0;
            continue;
        }
        out[i] = warp_detail::vertex(map, input[i], side);
        if (i && present(mask, i - 1) && input[i] != input[i - 1] && out[i] == out[i - 1]) {
            throw std::range_error("Mapped segment collapsed");
        }
    }
}

void warp_clip(const Map2 &map, std::span<const Point2> path, XYXY window,
               std::span<PathClip<Point2>> out, Presence mask) {
    buf::check_batch(path, out);
    buf::disjoint(mask, out);
    warp_detail::check(window);
    std::vector<Point2> mapped(path.size());
    warp_path(map, path, mapped, mask);
    clip(mapped, {window.x1, window.y1}, {window.x2, window.y2}, out, mask);
    const auto &m = map.matrix();
    if (m[6] == 0 && m[7] == 0) {
        return;
    }
    // Invert the rational interpolation of endpoint weights. Using the
    // destination fraction directly would move a source landmark.
    auto weight = [&](Point2 p) {
        return static_cast<long double>(m[6]) * p.x + static_cast<long double>(m[7]) * p.y + m[8];
    };
    for (std::size_t i = 0; i + 1 < out.size(); ++i) {
        auto &piece = out[i];
        if (piece.kind == HitKind::empty || piece.isolated) {
            continue;
        }
        auto a = weight(path[i]), b = weight(path[i + 1]);
        auto source = [&](double u) {
            return static_cast<double>(u * a / ((1.L - u) * b + u * a));
        };
        piece.t0 = source(piece.t0);
        piece.t1 = source(piece.t1);
        if (piece.kind == HitKind::interval && piece.t0 == piece.t1) {
            throw std::range_error("Source interval collapsed");
        }
    }
}

} // namespace didpix::geo
