#include "cuboids_shape.hpp"
#include <didpix/buf/access.hpp>
#include <didpix/geo/pred.hpp>
#include <algorithm>
#include <tuple>

namespace didpix::geo {

namespace {

struct Local {
    Point3 center;
    Rotation back;
    Vec3 h;

    explicit Local(const Cuboid &b)
        : center(b.center), back(inverse(b.rotation)), h(cuboid_detail::half(b)) {}

    Location classify(Point3 p) const {
        require_finite(p);
        auto v = back.apply(p - center);
        const auto d = std::max({std::abs(v.x) - h.x, std::abs(v.y) - h.y, std::abs(v.z) - h.z});
        return d > 0 ? Location::outside : d < 0 ? Location::inside : Location::boundary;
    }
};

} // namespace

Vertices3 corners(const Cuboid &b) {
    auto h = cuboid_detail::half(b);
    Vertices3 out;
    for (unsigned i = 0; i < 8; ++i) {
        out[i] = b.center + b.rotation.apply(cuboid_detail::offset(h, i));
        if (!finite(out[i])) {
            throw std::range_error("Cuboid corner overflow");
        }
    }
    return out;
}

double volume(const Cuboid &b) {
    cuboid_detail::half(b);
    const auto [x, y, z] = b.size;
    return cuboid_detail::positive(static_cast<long double>(x) * y * z);
}

double surface_area(const Cuboid &b) {
    cuboid_detail::half(b);
    const long double x = b.size.x, y = b.size.y, z = b.size.z;
    return cuboid_detail::positive(2 * (x * y + y * z + z * x));
}

Location locate(const Cuboid &b, Point3 p) {
    return Local(b).classify(p);
}

bool contains(const Cuboid &b, Point3 p) {
    return locate(b, p) == Location::inside;
}

bool covers(const Cuboid &b, Point3 p) {
    return locate(b, p) != Location::outside;
}

bool covers(const Cuboid &a, const Cuboid &b) {
    const Local outer(a);
    const auto delta = outer.back.apply(b.center - a.center);
    auto h = cuboid_detail::half(b);
    const auto r = b.rotation.quaternion() == a.rotation.quaternion()
                       ? Rotation{}
                       : then(b.rotation, outer.back);
    for (unsigned i = 0; i < 8; ++i) {
        auto v = delta + r.apply(cuboid_detail::offset(h, i));
        if (std::abs(v.x) > outer.h.x || std::abs(v.y) > outer.h.y || std::abs(v.z) > outer.h.z) {
            return false;
        }
    }
    return true;
}

void locate(const Cuboid &b, std::span<const Point3> input, std::span<Location> output) {
    buf::check_batch(input, output);
    const Local local(b);
    for (std::size_t i = 0; i < input.size(); ++i) {
        output[i] = local.classify(input[i]);
    }
}

Polygon footprint(const Cuboid &box) {
    auto v = corners(box);
    std::array<Point2, 8> p;
    for (unsigned i = 0; i < 8; ++i) {
        p[i] = {v[i].x, v[i].y};
    }
    std::sort(p.begin(), p.end(),
              [](Point2 a, Point2 b) { return std::tie(a.x, a.y) < std::tie(b.x, b.y); });
    auto end = std::unique(p.begin(), p.end());
    // Andrew monotone chains discard interior and collinear projected points.
    Ring hull;
    hull.reserve(9);
    auto append = [&](Point2 q, std::size_t base) {
        while (hull.size() >= base + 2 && orientation(hull[hull.size() - 2], hull.back(), q) <= 0) {
            hull.pop_back();
        }
        hull.push_back(q);
    };
    for (auto it = p.begin(); it != end; ++it) {
        append(*it, 0);
    }
    const auto base = hull.size() - 1;
    while (end != p.begin() + 1) {
        --end;
        append(*(end - 1), base);
    }
    if (hull.size() < 4) {
        throw std::range_error("Cuboid footprint lost precision");
    }
    hull.pop_back();
    return {std::move(hull), {}};
}

} // namespace didpix::geo
