#include "openlabel.hpp"
#include <algorithm>
#include <cmath>

namespace didpix::fmt::openlabel {

using namespace detail;

namespace {

template <size_t N>
std::array<double, N> numbers(const J &v) {
    if (!v.IsArray() || v.Size() != N) {
        throw Invalid("transform dimensions");
    }
    std::array<double, N> out;
    for (unsigned i = 0; i < N; ++i) {
        if (!v[i].IsNumber() || !std::isfinite(v[i].GetDouble())) {
            throw Invalid("transform value");
        }
        out[i] = v[i].GetDouble();
    }
    return out;
}

geo::Frame frame(const Index &ix, Text id) {
    auto it = ix.spaces.find(id);
    if (it == ix.spaces.end()) {
        throw Invalid("coordinate reference");
    }
    return {it->second};
}

std::optional<geo::Pose> rigid(const J &data, geo::Frame src, geo::Frame dst) {
    if (auto m = member(data, "matrix4x4")) {
        auto a = numbers<16>(*m);
        if (a[12] != 0 || a[13] != 0 || a[14] != 0 || a[15] != 1) {
            return {};
        }
        try {
            auto r = geo::basis({a[0], a[4], a[8]}, {a[1], a[5], a[9]}, {a[2], a[6], a[10]});
            return geo::Pose(src, dst, r, {a[3], a[7], a[11]});
        } catch (const std::invalid_argument &) {
            return {};
        }
    }
    auto [x, y, z] = numbers<3>(get(data, "translation"));
    geo::Rotation r;
    if (auto q = member(data, "quaternion")) {
        auto [i, j, k, w] = numbers<4>(*q);
        r = quaternion(i, j, k, w);
    } else {
        auto [a, b, c] = numbers<3>(get(data, "euler_angles"));
        auto order = text(data, "sequence");
        r = euler({a, b, c}, order.empty() ? "ZYX" : order);
    }
    return geo::Pose(src, dst, r, {x, y, z});
}

void add(Index &ix, std::string id, std::string source, std::string target, std::optional<Id> time,
         const J &data) {
    auto from = frame(ix, source), to = frame(ix, target);
    if (from.id == to.id) {
        throw Invalid("self transform");
    }
    auto pose = rigid(data, from, to);
    ix.poses[time].push_back(ix.evidence.transforms.size());
    ix.evidence.transforms.push_back(
        {std::move(id), std::move(source), std::move(target), time, pose});
}

} // namespace

geo::Rotation detail::quaternion(double x, double y, double z, double w) {
    if (std::abs(x * x + y * y + z * z + w * w - 1) > 1e-5) {
        throw Invalid("quaternion norm");
    }
    return {w, x, y, z};
}

geo::Rotation detail::euler(geo::Vec3 angles, Text order) {
    if (order.size() != 3 || order[0] == order[1] || order[1] == order[2]) {
        throw Invalid("Euler order");
    }
    auto rotate = [](char axis, double angle) {
        if (axis == 'X') {
            return geo::axis_angle({1, 0, 0}, angle);
        }
        if (axis == 'Y') {
            return geo::axis_angle({0, 1, 0}, angle);
        }
        if (axis == 'Z') {
            return geo::axis_angle({0, 0, 1}, angle);
        }
        throw Invalid("Euler axis");
    };
    // R0 R1 R2 acts on column vectors from right to left.
    return geo::then(geo::then(rotate(order[2], angles.z), rotate(order[1], angles.y)),
                     rotate(order[0], angles.x));
}

void detail::coordinates(const J &root, Index &ix, const Limits &limits) {
    auto &systems = ix.evidence.coordinates;
    auto map = member(root, "coordinate_systems");
    fields(map, [&](std::string name, const J &v) {
        ix.item(limits);
        if (name.empty()) {
            throw Invalid("coordinate system name");
        }
        ix.spaces.emplace(name, systems.size());
        systems.push_back({name, text(v, "parent", true), text(v, "type", true)});
    });
    std::vector<unsigned char> state(systems.size());
    std::vector<size_t> path;
    for (size_t i = 0; i < systems.size(); ++i) {
        path.clear();
        for (size_t j = i; state[j] != 2;) {
            if (state[j] == 1) {
                throw Invalid("coordinate cycle");
            }
            state[j] = 1;
            path.push_back(j);
            auto &parent = systems[j].parent;
            if (parent.empty()) {
                break;
            }
            j = frame(ix, parent).id;
        }
        for (auto j : path) {
            state[j] = 2;
        }
    }
    fields(map, [&](std::string name, const J &v) {
        auto &system = systems[ix.spaces.at(name)];
        if (auto children = member(v, "children")) {
            if (!children->IsArray()) {
                throw Invalid("children");
            }
            std::set<Text> seen;
            for (auto &child : children->GetArray()) {
                Text id = json::text(child);
                if (!seen.insert(id).second || systems[frame(ix, id).id].parent != name) {
                    throw Invalid("child reference");
                }
            }
        }
        if (auto p = member(v, "pose_wrt_parent")) {
            add(ix, name, name, system.parent, {}, *p);
        }
    });
}

void detail::transforms(const J &props, Id time, Index &ix, const Limits &limits) {
    std::set<std::pair<std::string, std::string>> edges;
    fields(member(props, "transforms"), [&](std::string name, const J &v) {
        ix.item(limits);
        auto src = text(v, "src", true), dst = text(v, "dst", true);
        if (!edges.insert(std::minmax(src, dst)).second) {
            throw Invalid("duplicate transform");
        }
        add(ix, std::move(name), src, dst, time, get(v, "transform_src_to_dst"));
    });
}

std::optional<geo::Pose> Document::pose(Text source, Text target, std::optional<Id> time) const {
    auto &ix = *index_;
    auto from = frame(ix, source), to = frame(ix, target);
    std::vector<std::vector<geo::Pose>> edges(ix.spaces.size());
    std::set<std::pair<Id, Id>> supplied;
    auto collect = [&](std::optional<Id> at) {
        auto it = ix.poses.find(at);
        if (it == ix.poses.end()) {
            return;
        }
        for (auto i : it->second) {
            auto &transform = ix.evidence.transforms[i];
            auto a = frame(ix, transform.source).id, b = frame(ix, transform.target).id;
            if (!supplied.insert(std::minmax(a, b)).second || !transform.pose) {
                continue;
            }
            edges[a].push_back(*transform.pose);
            edges[b].push_back(geo::inverse(*transform.pose));
        }
    };
    // Frame-local evidence has priority over a static pose for the same pair.
    if (time) {
        collect(time);
    }
    collect({});
    std::vector<bool> seen(edges.size());
    seen[from.id] = true;
    std::vector<geo::Pose> queue{geo::Pose(from, from)};
    for (size_t i = 0; i < queue.size(); ++i) {
        auto current = queue[i];
        if (current.target() == to) {
            return current;
        }
        for (auto &edge : edges[current.target().id]) {
            if (seen[edge.target().id]) {
                continue;
            }
            seen[edge.target().id] = true;
            queue.push_back(geo::then(current, edge));
        }
    }
    return {};
}

} // namespace didpix::fmt::openlabel
