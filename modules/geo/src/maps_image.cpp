#include <didpix/geo/maps.hpp>
#include <algorithm>
#include <numbers>

namespace didpix::geo {

namespace {

void require_size(Extent2 s) {
    if (!s.width || !s.height) {
        throw std::invalid_argument("Empty frame");
    }
}

} // namespace

Map2 translate(Vec2 v) {
    return Map2({1, 0, v.x, 0, 1, v.y, 0, 0, 1});
}

Map2 scale(double x, double y) {
    return Map2({x, 0, 0, 0, y, 0, 0, 0, 1});
}

Map2 crop(Point2 origin) {
    return translate({-origin.x, -origin.y});
}

Map2 rotate(double angle, Point2 p) {
    if (!std::isfinite(angle)) {
        throw std::invalid_argument("Nonfinite rotation");
    }
    // Preserve quarter turns exactly so axis-aligned edges stay on their grid.
    int q = 0;
    const auto r = std::remquo(angle, std::numbers::pi / 2, &q);
    double c = std::cos(r), s = std::sin(r);
    for (int i = 0; i < (q % 4 + 4) % 4; ++i) {
        const auto previous = c;
        c = -s;
        s = previous;
    }
    return Map2({c, -s, p.x * (1 - c) + p.y * s, s, c, p.y * (1 - c) - p.x * s, 0, 0, 1});
}

Map2 resize(Extent2 from, Extent2 to, Pixels convention) {
    require_size(from);
    require_size(to);
    const double x = double(to.width) / from.width, y = double(to.height) / from.height;
    const double center = convention == Pixels::centers ? 0.5 : 0;
    return Map2({x, 0, (x - 1) * center, 0, y, (y - 1) * center, 0, 0, 1});
}

Map2 flip(Extent2 size, bool h, bool v, Pixels convention) {
    require_size(size);
    const double delta = convention == Pixels::centers ? 1 : 0;
    return Map2({h ? -1. : 1., 0, h ? size.width - delta : 0, 0, v ? -1. : 1.,
                 v ? size.height - delta : 0, 0, 0, 1});
}

Padding letterbox(Extent2 from, Extent2 to, Pixels convention) {
    require_size(from);
    require_size(to);
    // The two products fit in 64 bits. Compare before rounding to avoid a pixel overrun.
    const auto h = std::uint64_t{to.width} * from.height;
    const auto w = std::uint64_t{to.height} * from.width;
    auto rounded = [](std::uint64_t num, std::uint32_t den) {
        return std::max(std::uint32_t{1}, static_cast<std::uint32_t>((num + den / 2) / den));
    };
    Extent2 fit = to;
    if (h <= w) {
        fit.height = rounded(h, from.width);
    } else {
        fit.width = rounded(w, from.height);
    }
    const auto x = to.width - fit.width, y = to.height - fit.height;
    return {then(resize(from, fit, convention), translate({double(x / 2), double(y / 2)})),
            fit,
            x / 2,
            y / 2,
            x - x / 2,
            y - y / 2};
}

} // namespace didpix::geo
