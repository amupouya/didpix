#include <didpix/apps/debugger/spatial.hpp>

#include <algorithm>

namespace didpix::apps::debugger {

Trail follow(Entity start, std::span<const Layer> layers, bool reverse, data::Limits limits) {
    limits.check(layers.size());
    Trail out{{}, {start}};
    size_t seen = 0, bytes = 0, emitted = 0;
    std::vector<Entity> next;
    for (size_t n = 0; n < layers.size() && !out.endpoints.empty(); ++n) {
        auto &layer = layers[reverse ? layers.size() - 1 - n : n];
        if (layer.links.size() > limits.rows - seen) {
            throw std::length_error("Spatial link limit");
        }
        seen += layer.links.size();
        limits.charge(bytes, 1, sizeof(Layer));
        auto &step = out.steps.emplace_back(Layer{layer.stage, layer.phase, {}});
        next.clear();
        std::vector<bool> found(out.endpoints.size());
        for (auto &link : layer.links) {
            limits.check();
            if ((link.status == Status::mapped) != link.to.has_value()) {
                throw std::invalid_argument("Inconsistent spatial correspondence");
            }
            if (reverse && !link.to) {
                continue;
            }
            auto key = reverse ? *link.to : link.from;
            auto it = std::ranges::lower_bound(out.endpoints, key);
            if (it == out.endpoints.end() || *it != key) {
                continue;
            }
            found[it - out.endpoints.begin()] = true;
            limits.emit(++emitted);
            limits.charge(bytes, 1, sizeof(Link));
            step.links.push_back(link);
            if (link.status == Status::unknown) {
                out.incomplete = true;
            }
            if (link.to) {
                next.push_back(reverse ? link.from : *link.to);
            }
        }
        out.incomplete |= std::ranges::find(found, false) != found.end();
        std::ranges::sort(next);
        next.erase(std::ranges::unique(next).begin(), next.end());
        next.swap(out.endpoints);
    }
    return out;
}

Layer voxel_links(Id stage, scene::Source grid, const pipe::Representatives &points,
                  data::Limits limits) {
    auto &offsets = points.offsets;
    if (offsets.size() != points.points.size() + 1 || offsets.front() != 0 ||
        offsets.back() != points.contributors.size()) {
        throw std::invalid_argument("Invalid voxel offsets");
    }
    limits.check(points.contributors.size());
    limits.emit(points.contributors.size());
    size_t bytes = 0;
    limits.charge(bytes, points.contributors.size(), sizeof(Link));
    Layer out{stage, Phase::voxelization, {}};
    out.links.reserve(points.contributors.size());
    for (size_t i = 0; i < points.points.size(); ++i) {
        if (offsets[i] >= offsets[i + 1] || offsets[i + 1] > points.contributors.size()) {
            throw std::invalid_argument("Empty or invalid voxel group");
        }
        Entity target{Kind::voxel, grid.scene, grid.sensor, grid.sample, points.points[i].voxel};
        for (size_t j = offsets[i]; j < offsets[i + 1]; ++j) {
            limits.check();
            auto [s, id] = points.contributors[j];
            out.links.push_back({{Kind::point, s.scene, s.sensor, s.sample, id}, target});
        }
    }
    return out;
}

} // namespace didpix::apps::debugger
