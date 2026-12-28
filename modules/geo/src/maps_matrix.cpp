#include <didpix/geo/maps.hpp>
#include <didpix/buf/access.hpp>

#include <algorithm>

namespace didpix::geo {

namespace {

using Wide = std::array<long double, 9>;

// Normalize before products so a common scale cannot overflow the cofactors.
Wide scaled(const Map2::Matrix &m) {
    double max = 0;
    for (double x : m) {
        if (!std::isfinite(x)) {
            throw std::invalid_argument("Nonfinite map coefficient");
        }
        max = std::max(max, std::abs(x));
    }
    if (!max) {
        throw std::invalid_argument("Zero map");
    }
    Wide a{};
    const int power = std::ilogb(max);
    for (int i = 0; i < 9; ++i) {
        a[i] = std::scalbn(static_cast<long double>(m[i]), -power);
    }
    return a;
}

Wide adj(const Wide &a) {
    return {a[4] * a[8] - a[5] * a[7], a[2] * a[7] - a[1] * a[8], a[1] * a[5] - a[2] * a[4],
            a[5] * a[6] - a[3] * a[8], a[0] * a[8] - a[2] * a[6], a[2] * a[3] - a[0] * a[5],
            a[3] * a[7] - a[4] * a[6], a[1] * a[6] - a[0] * a[7], a[0] * a[4] - a[1] * a[3]};
}

Map2 narrow(const Wide &a) {
    long double max = 0;
    for (auto v : a) {
        max = std::max(max, std::abs(v));
    }
    if (!max || !std::isfinite(max)) {
        throw std::range_error("Unrepresentable homography");
    }
    Map2::Matrix out{};
    for (int i = 0; i < 9; ++i) {
        out[i] = static_cast<double>(std::scalbn(a[i], -std::ilogb(max)));
        if (a[i] != 0 && out[i] == 0) {
            throw std::range_error("Homography coefficient underflow");
        }
    }
    return Map2(out);
}

} // namespace

Map2::Map2(Matrix matrix) : m_(matrix) {
    const auto a = scaled(matrix), c = adj(a);
    if (a[0] * c[0] + a[1] * c[3] + a[2] * c[6] == 0) {
        throw std::invalid_argument("Singular homography");
    }
}

Map2 then(const Map2 &first, const Map2 &second) {
    const auto a = scaled(second.matrix()), b = scaled(first.matrix());
    Wide m{};
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            for (int k = 0; k < 3; ++k) {
                m[3 * r + c] += a[3 * r + k] * b[3 * k + c];
            }
        }
    }
    return narrow(m);
}

Map2 inverse(const Map2 &m) {
    return narrow(adj(scaled(m.matrix())));
}

Mapped map_point(const Map2 &map, Point2 p) {
    require_finite(p);
    const auto &m = map.matrix();
    auto row = [&](int i) {
        return static_cast<long double>(m[i]) * p.x + static_cast<long double>(m[i + 1]) * p.y +
               m[i + 2];
    };
    const auto w = row(6);
    if (!w) {
        return {{}, 0};
    }
    Point2 result{static_cast<double>(row(0) / w), static_cast<double>(row(3) / w)};
    if (!std::isfinite(w) || !finite(result)) {
        throw std::range_error("Unrepresentable mapped point");
    }
    return {result, w > 0 ? 1 : -1};
}

void map_points(const Map2 &map, std::span<const Point2> input, std::span<Mapped> output) {
    buf::check_batch(input, output);
    for (std::size_t i = 0; i < input.size(); ++i) {
        output[i] = map_point(map, input[i]);
    }
}

} // namespace didpix::geo
