#include <didpix/geo/mesh.hpp>
#include <didpix/buf/access.hpp>
#include <algorithm>
#include <limits>

namespace didpix::geo {

namespace {

constexpr double inf = std::numeric_limits<double>::infinity();

// Slab intersections give a lower bound for every triangle in this subtree.
double entry(Point3 o, Vec3 d, Point3 lo, Point3 hi) {
    double near = 0, far = inf;
    auto slab = [&](double p, double v, double a, double b) {
        if (!v) {
            return a <= p && p <= b;
        }
        auto t = (a - p) / v, u = (b - p) / v;
        near = std::max(near, std::min(t, u));
        far = std::min(far, std::max(t, u));
        return near <= far;
    };
    return slab(o.x, d.x, lo.x, hi.x) && slab(o.y, d.y, lo.y, hi.y) && slab(o.z, d.z, lo.z, hi.z)
               ? near
               : inf;
}

// Ray and nearest-point queries share the barycentric interior test. Only a
// nearest-point query falls back to the edges when the projection is outside.
template <bool cast>
void test_face(const Mesh &mesh, std::size_t face, Point3 o, Vec3 d,
               std::optional<SurfaceHit> &best) {
    const auto vertices = mesh.vertices();
    auto [a, b, c] = mesh.faces()[face];
    const std::array p{vertices[a], vertices[b], vertices[c]};
    const auto ab = p[1] - p[0], ac = p[2] - p[0];
    const auto [n, area] = mesh.measure(face);
    auto add = [&](Point3 q, std::array<double, 3> weights) {
        const auto dist = distance(q, o);
        if (!best || dist < best->distance || (dist == best->distance && face < best->face)) {
            best = SurfaceHit{face, q, dist, weights};
        }
    };
    Point3 q;
    if constexpr (cast) {
        const auto denom = dot(d, n);
        if (denom == 0) {
            return;
        }
        const auto t = dot(p[0] - o, n) / denom;
        if (t < 0) {
            return;
        }
        q = o + d * t;
    } else {
        q = o + n * dot(p[0] - o, n);
    }
    const auto aq = q - p[0];
    const auto u = dot(cross(aq, ac), n) / (2 * area), v = dot(cross(ab, aq), n) / (2 * area);
    if (u >= 0 && v >= 0 && u + v <= 1) {
        add(q, {1 - (u + v), u, v});
        return;
    }
    if constexpr (!cast) {
        // An exterior projection has its nearest point on a closed edge.
        for (unsigned j = 0; j < 3; ++j) {
            auto k = (j + 1) % 3;
            auto edge = p[k] - p[j];
            auto t = std::clamp(dot(o - p[j], edge) / dot(edge, edge), 0., 1.);
            std::array<double, 3> w{};
            w[j] = 1 - t;
            w[k] = t;
            add(p[j] + edge * t, w);
        }
    }
}

} // namespace

template <bool cast> std::optional<SurfaceHit> Mesh::query(Point3 o, Vec3 d) const {
    require_finite(o);
    if (nodes_.empty()) {
        return {};
    }
    std::optional<SurfaceHit> best;
    auto bound = [&](std::size_t id) {
        const auto &[lo, hi, begin, end, left, right] = nodes_[id];
        if constexpr (cast) {
            return entry(o, d, lo, hi);
        }
        return distance(o, Point3{std::clamp(o.x, lo.x, hi.x), std::clamp(o.y, lo.y, hi.y),
                                  std::clamp(o.z, lo.z, hi.z)});
    };

    // Visit the nearer child first to tighten the bound. Equal distances
    // remain eligible because ties are broken by the original face index.
    auto visit = [&](auto &&self, std::size_t id, double lower) -> void {
        if (lower == inf || (best && lower > best->distance)) {
            return;
        }
        const auto &node = nodes_[id];
        if (node.left) {
            auto a = node.left, b = node.right;
            auto x = bound(a), y = bound(b);
            if (y < x) {
                std::swap(a, b);
                std::swap(x, y);
            }
            self(self, a, x);
            self(self, b, y);
            return;
        }
        for (auto i = node.begin; i < node.end; ++i) {
            const auto face = order_[i];
            test_face<cast>(*this, face, o, d, best);
        }
    };
    visit(visit, 0, bound(0));
    return best;
}

std::optional<SurfaceHit> Mesh::hit(Ray r) const {
    return query<true>(r.origin, unit(r.direction));
}

std::optional<SurfaceHit> Mesh::nearest(Point3 p) const {
    return query<false>(p, {});
}

void Mesh::hit(std::span<const Ray> r, std::span<std::optional<SurfaceHit>> out) const {
    buf::check_batch(r, out);
    for (std::size_t i = 0; i < r.size(); ++i) {
        out[i] = hit(r[i]);
    }
}

void Mesh::nearest(std::span<const Point3> p, std::span<std::optional<SurfaceHit>> out) const {
    buf::check_batch(p, out);
    for (std::size_t i = 0; i < p.size(); ++i) {
        out[i] = nearest(p[i]);
    }
}

} // namespace didpix::geo
