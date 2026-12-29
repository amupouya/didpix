#include <didpix/scene/mesh.hpp>
#include <didpix/buf/access.hpp>
#include <algorithm>
#include <tuple>
#include <utility>

namespace didpix::scene {

Surface::Surface(geo::Mesh geometry, Attributes vertices, Attributes faces, Shading shading)
    : geometry_(std::move(geometry)), vertices_(std::move(vertices)), faces_(std::move(faces)),
      shading_(shading) {
    // Vertex and face attributes use different index spaces. Validate both before attaching any
    // shading data.
    if (vertices_.size() != geometry_.vertices().size() ||
        faces_.size() != geometry_.faces().size() || vertices_.source() != faces_.source()) {
        throw std::invalid_argument("Mesh attribute mismatch");
    }
    if ((!shading.normals.empty() && shading.normals.size() != vertices_.size()) ||
        (!shading.uv.empty() && shading.uv.size() != faces_.size()) ||
        (!shading.textures.empty() &&
         (shading.textures.size() != faces_.size() || shading.uv.empty()))) {
        throw std::invalid_argument("Invalid mesh shading dimensions");
    }
    for (auto n : shading.normals) {
        (void)geo::unit(n);
    }
    for (const auto &uv : shading.uv) {
        for (auto p : uv) {
            geo::require_finite(p);
        }
    }
}

SurfaceSample Surface::sample(std::size_t id, std::array<double, 3> w) const {
    const auto ref = faces_.ref(id);
    for (double t : w) {
        if (!(t >= 0 && t <= 1)) {
            throw std::invalid_argument("Invalid barycentric weight");
        }
    }
    if (std::abs(w[0] + w[1] + w[2] - 1) > 1e-10) {
        throw std::invalid_argument("Weights must sum to one");
    }
    const auto triangle = geometry_.faces()[id];
    SurfaceSample result{ref, {}, {}, {}, {}, {}};
    geo::Vec3 normal{};
    geo::Point2 uv{};
    for (int i = 0; i < 3; ++i) {
        auto v = triangle[i];
        result.vertices[i] = vertices_.ref(v);
        result.point = result.point + (geometry_.vertices()[v] - geo::Point3{}) * w[i];
        if (!shading_.normals.empty()) {
            normal = normal + shading_.normals[v] * w[i];
        }
        if (!shading_.uv.empty()) {
            uv = uv + (shading_.uv[id][i] - geo::Point2{}) * w[i];
        }
    }
    geo::require_finite(result.point);
    result.normal = shading_.normals.empty() ? geometry_.measure(id).normal : geo::unit(normal);
    if (!shading_.uv.empty()) {
        geo::require_finite(uv);
        result.uv = uv;
    }
    if (!shading_.textures.empty()) {
        result.texture = shading_.textures[id];
    }
    return result;
}

namespace {

template <class Pair, class Key>
void report(const Attributes &faces, std::span<Pair> links, Key key, std::span<Coverage> out,
            const std::stop_token &stop) {
    tensor::checkpoint(stop);
    if (out.size() != faces.size()) {
        throw std::invalid_argument("Mesh report length mismatch");
    }
    buf::disjoint(links, out);
    std::ranges::sort(links, {}, [&](const auto &pair) { return std::pair(key(pair), pair.face); });
    for (std::size_t i = 0; i < out.size(); ++i) {
        if ((i & 4095u) == 0) {
            tensor::checkpoint(stop);
        }
        out[i] = {faces.ref(i), 0, 0};
    }
    for (std::size_t i = 0; i < links.size();) {
        tensor::checkpoint(stop);
        std::size_t end = i + 1;
        while (end < links.size() && key(links[i]) == key(links[end])) {
            ++end;
        }
        const bool shared = links[i].face != links[end - 1].face;
        for (auto j = i; j < end; ++j) {
            const auto f = links[j].face;
            if (f >= out.size()) {
                throw std::out_of_range("Unknown source face");
            }
            if (j > i && links[j - 1].face == f) {
                continue;
            }
            ++out[f].targets;
            out[f].shared += shared;
        }
        i = end;
    }
}

} // namespace

void Surface::audit(std::span<Link> links, std::span<Coverage> out,
                    const std::stop_token &stop) const {
    report(faces_, links, [](Link link) { return link.target; }, out, stop);
}

std::vector<geo::FaceCell> Surface::voxelize(const geo::Grid3 &grid, geo::VoxelBudget budget,
                                             std::span<Coverage> out,
                                             const std::stop_token &stop) const {
    if (out.size() != faces_.size()) {
        throw std::invalid_argument("Mesh report length mismatch");
    }
    auto pairs = geometry_.voxels(grid, budget, stop);
    report(
        faces_, std::span(pairs),
        [](geo::FaceCell p) { return std::tuple(p.cell.z, p.cell.y, p.cell.x); }, out, stop);
    return pairs;
}

} // namespace didpix::scene
