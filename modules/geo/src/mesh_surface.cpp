#include <didpix/geo/mesh.hpp>
#include <didpix/geo/pred.hpp>
#include <algorithm>
#include <numeric>

namespace didpix::geo {

Mesh::Mesh(std::vector<Point3> vertices, std::vector<Face> faces)
    : vertices_(std::move(vertices)), faces_(std::move(faces)), order_(faces_.size()) {
    for (auto p : vertices_) {
        require_finite(p);
    }
    long double sum = 0;
    for (std::size_t i = 0; i < faces_.size(); ++i) {
        const auto [a, b, c] = faces_[i];
        if (std::max({a, b, c}) >= vertices_.size()) {
            throw std::invalid_argument("Invalid vertex index");
        }
        if (collinear(vertices_[a], vertices_[b], vertices_[c])) {
            throw std::invalid_argument("Degenerate triangle");
        }
        sum += measure(i).area;
    }
    area_ = static_cast<double>(sum);
    if (!std::isfinite(area_)) {
        throw std::range_error("Surface area out of range");
    }
    std::iota(order_.begin(), order_.end(), 0);
    if (!order_.empty()) {
        build(0, order_.size());
    }
}

FaceMetrics Mesh::measure(std::size_t face) const {
    const auto [a, b, c] = faces_.at(face);
    auto n = cross(vertices_[b] - vertices_[a], vertices_[c] - vertices_[a]);
    const auto len = norm(n);
    if (!(len / 2 > 0) || !std::isfinite(1 / len)) {
        throw std::range_error("Face area out of range");
    }
    return {n * (1 / len), len / 2};
}

// Split the longest spatial axis at its median. Reorder only indices, so
// annotations and interpolated vertex attributes keep their original IDs.
std::size_t Mesh::build(std::size_t begin, std::size_t end) {
    auto lo = vertices_[faces_[order_[begin]][0]], hi = lo;
    for (auto i = begin; i < end; ++i) {
        for (auto v : faces_[order_[i]]) {
            auto p = vertices_[v];
            lo = {std::min(lo.x, p.x), std::min(lo.y, p.y), std::min(lo.z, p.z)};
            hi = {std::max(hi.x, p.x), std::max(hi.y, p.y), std::max(hi.z, p.z)};
        }
    }
    auto id = nodes_.size();
    nodes_.push_back({lo, hi, begin, end});
    if (end - begin <= 6) {
        return id;
    }
    auto d = hi - lo;
    auto coord = [&](Point3 p) {
        return d.x >= d.y && d.x >= d.z ? p.x : (d.y >= d.z ? p.y : p.z);
    };
    auto center = [&](std::size_t i) {
        const auto [a, b, c] = faces_[i];
        return coord(vertices_[a]) / 3 + coord(vertices_[b]) / 3 + coord(vertices_[c]) / 3;
    };
    const auto mid = std::midpoint(begin, end);
    std::nth_element(order_.begin() + begin, order_.begin() + mid, order_.begin() + end,
                     [&](auto a, auto b) { return center(a) < center(b); });
    nodes_[id].left = build(begin, mid);
    nodes_[id].right = build(mid, end);
    return id;
}

} // namespace didpix::geo
