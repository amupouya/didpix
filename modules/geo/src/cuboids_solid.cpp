#include "cuboids_shape.hpp"
#include <didpix/buf/access.hpp>
#include <algorithm>
#include <limits>

namespace didpix::geo {

namespace {

// A convex intersection has at most twelve supporting planes. Leave space
// for redundant collinear vertices at contacts. No heap storage for IoU.
struct Loop {
    std::array<Vec3, 24> v;
    unsigned count = 0;

    void append(Vec3 p) {
        if (count == 0 || v[count - 1] != p) {
            v.at(count++) = p;
        }
    }

    void unique(Vec3 p) {
        if (std::find(v.begin(), v.begin() + count, p) == v.begin() + count) {
            append(p);
        }
    }
};

struct Body {
    std::array<Loop, 12> faces;
    unsigned count = 6;

    explicit Body(Vec3 h) {
        constexpr unsigned indices[6][4] = {{0, 4, 6, 2}, {1, 3, 7, 5}, {0, 1, 5, 4},
                                            {2, 6, 7, 3}, {0, 2, 3, 1}, {4, 5, 7, 6}};
        for (unsigned i = 0; i < 6; ++i) {
            for (auto j : indices[i]) {
                faces[i].append(cuboid_detail::offset(h, j));
            }
        }
    }

    // Clip each outward loop against dot(n,p) <= d. Interpolate from the
    // inside endpoint on both incident faces for bit-identical shared edges.
    void cut(Vec3 n, double d) {
        unsigned kept = 0;
        bool inside = false, outside = false;
        Loop cap;
        for (unsigned i = 0; i < count; ++i) {
            const auto &f = faces[i];
            Loop next;
            auto last = f.v[f.count - 1];
            auto prev = dot(last, n) - d;
            for (unsigned j = 0; j < f.count; ++j) {
                const auto p = f.v[j];
                const auto side = dot(p, n) - d;
                inside |= side < 0;
                outside |= side > 0;
                if ((prev < 0 && side > 0) || (prev > 0 && side < 0)) {
                    const auto a = prev < 0 ? last : p, b = prev < 0 ? p : last;
                    const auto u = std::min(prev, side), v = std::max(prev, side);
                    const auto q = a + (b - a) * (u / (u - v));
                    next.append(q);
                    cap.unique(q);
                }
                if (side <= 0) {
                    next.append(p);
                }
                if (side == 0) {
                    cap.unique(p);
                }
                prev = side;
                last = p;
            }
            if (next.count > 1 && next.v[next.count - 1] == next.v[0]) {
                --next.count;
            }
            if (next.count >= 3) {
                auto &dest = faces[kept++];
                dest.count = next.count;
                std::copy_n(next.v.begin(), next.count, dest.v.begin());
            }
        }
        count = inside ? kept : 0;
        if (!inside || !outside || cap.count < 3) {
            return;
        }
        // Order cut points about their mean in an outward right-handed basis.
        Vec3 center{};
        for (unsigned i = 0; i < cap.count; ++i) {
            center = center + cap.v[i] * (1. / cap.count);
        }
        const auto x = unit(cross(n, std::abs(n.x) < .8 ? Vec3{1, 0, 0} : Vec3{0, 1, 0})),
                   y = cross(n, x);

        struct Polar {
            Vec3 point;
            double angle;
        };

        std::array<Polar, 24> order;
        for (unsigned i = 0; i < cap.count; ++i) {
            const auto r = cap.v[i] - center;
            order[i] = {cap.v[i], std::atan2(dot(r, y), dot(r, x))};
        }
        std::sort(order.begin(), order.begin() + cap.count,
                  [](auto a, auto b) { return a.angle < b.angle; });
        auto &face = faces.at(count++);
        face.count = 0;
        for (unsigned i = 0; i < cap.count; ++i) {
            face.append(order[i].point);
        }
    }

    double measure() const {
        if (!count) {
            return 0;
        }
        // The first vertex lies inside every closed half-space. Tetrahedra
        // from it to the opposite faces have nonnegative oriented volume.
        const auto root = faces[0].v[0];
        long double sum = 0;
        for (unsigned i = 0; i < count; ++i) {
            const auto &f = faces[i];
            auto a = f.v[0] - root;
            for (unsigned j = 2; j < f.count; ++j) {
                const auto b = f.v[j - 1] - root, c = f.v[j] - root;
                sum += dot(a, cross(b, c));
            }
        }
        if (!std::isfinite(sum) || sum < 0) {
            throw std::range_error("Invalid clipped volume");
        }
        return sum == 0 ? 0 : cuboid_detail::positive(sum / 6);
    }

    Solid export_world(const Cuboid &ref) const {
        Solid result{{}, measure()};
        if (!result.volume) {
            return result;
        }
        result.faces.resize(count);
        for (unsigned i = 0; i < count; ++i) {
            auto &loop = result.faces[i];
            loop.reserve(faces[i].count);
            for (unsigned j = 0; j < faces[i].count; ++j) {
                const auto p = ref.center + ref.rotation.apply(faces[i].v[j]);
                if (!finite(p)) {
                    throw std::range_error("Solid vertex overflow");
                }
                loop.push_back(p);
            }
        }
        return result;
    }
};

struct Reference {
    Point3 center;
    Rotation rotation, back;
    Vec3 h;
    double size;

    explicit Reference(const Cuboid &b)
        : center(b.center), rotation(b.rotation), back(inverse(rotation)),
          h(cuboid_detail::half(b)), size(volume(b)) {}

    void intersect(Body &body, const Cuboid &b) const {
        const auto extent = cuboid_detail::half(b);
        const auto delta = back.apply(b.center - center);
        const auto r =
            b.rotation.quaternion() == rotation.quaternion() ? Rotation{} : then(b.rotation, back);
        // Reject disjoint projections before cutting. The other separating
        // directions are handled by the actual convex intersection.
        auto slab = [&](Vec3 n, double half) {
            const double mid = dot(n, delta);
            const double radius = std::abs(n.x) * h.x + std::abs(n.y) * h.y + std::abs(n.z) * h.z;
            if (std::abs(mid) >= radius + half) {
                body.count = 0;
                return;
            }
            if (mid + half < radius) {
                body.cut(n, mid + half);
            }
            if (body.count && half - mid < radius) {
                body.cut(n * (-1), half - mid);
            }
        };
        slab(r.x_axis(), extent.x);
        if (body.count) {
            slab(r.y_axis(), extent.y);
        }
        if (body.count) {
            slab(r.z_axis(), extent.z);
        }
    }

    double shared_volume(const Cuboid &b) const {
        if (rotation.quaternion() == b.rotation.quaternion()) {
            // In a common orientation the three independent interval overlaps
            // give the exact product, including containment and edge contact.
            const auto delta = back.apply(b.center - center);
            auto span = [](double half, double length, double d) {
                return std::clamp(half + length * .5 - std::abs(d), 0., std::min(half * 2, length));
            };
            const long double x = span(h.x, b.size.x, delta.x);
            return static_cast<double>(x * span(h.y, b.size.y, delta.y) *
                                       span(h.z, b.size.z, delta.z));
        }
        Body body(h);
        intersect(body, b);
        return body.measure();
    }

    VolumeOverlap score(const Cuboid &b) const {
        const double other = volume(b);
        const auto [small, large] = std::minmax(size, other);
        const auto shared = std::min(small, shared_volume(b));
        const auto total = large + (small - shared);
        if (!std::isfinite(total) || (shared > 0 && shared / total == 0)) {
            throw std::range_error("Volume score out of range");
        }
        return {shared, total, shared / total};
    }
};

} // namespace

Solid clip(const Cuboid &b, Plane p) {
    require_finite(p.point);
    const auto back = inverse(b.rotation);
    Body body(cuboid_detail::half(b));
    auto n = back.apply(unit(p.normal));
    body.cut(n, dot(n, back.apply(p.point - b.center)));
    return body.export_world(b);
}

Solid intersection(const Cuboid &a, const Cuboid &b) {
    const Reference ref(a);
    Body body(ref.h);
    ref.intersect(body, b);
    return body.export_world(a);
}

VolumeOverlap overlap(const Cuboid &a, const Cuboid &b) {
    return Reference(a).score(b);
}

void overlap(std::span<const Cuboid> a, std::span<const Cuboid> b, std::span<VolumeOverlap> out) {
    buf::check_batch(a, out);
    buf::check_batch(b, out);
    for (std::size_t i = 0; i < a.size(); ++i) {
        out[i] = overlap(a[i], b[i]);
    }
}

void overlap(const Cuboid &a, std::span<const Cuboid> b, std::span<VolumeOverlap> out) {
    buf::check_batch(b, out);
    const Reference ref(a);
    for (std::size_t i = 0; i < b.size(); ++i) {
        out[i] = ref.score(b[i]);
    }
}

} // namespace didpix::geo
