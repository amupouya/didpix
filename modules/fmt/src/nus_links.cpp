#include "nus.hpp"
#include <algorithm>
#include <set>
namespace didpix::fmt::nus::detail {
size_t Index::resolve(Kind kind, Text token) const {
    auto it = keys.find({kind, token});
    if (it == keys.end()) {
        throw Invalid(kind, std::string(token), "missing token");
    }
    return it->second;
}
void Index::validate(const Limits &l) {
    using K = Kind;
    std::set<std::pair<size_t, size_t>> cameras, objects;
    std::set<std::pair<K, size_t>> sidecars;
    std::map<size_t, size_t> membership;
    offsets.reserve(rows.size() + 1);
    auto sample = [&](Text token) -> const Sample & {
        return std::get<Sample>(rows[resolve(K::sample, token)].payload);
    };
    auto calibration = [&](Text token) -> const Calibration & {
        return std::get<Calibration>(rows[resolve(K::calibrated_sensor, token)].payload);
    };
    auto sensor = [&](Text token) -> const Sensor & {
        return std::get<Sensor>(rows[resolve(K::sensor, token)].payload);
    };
    for (auto &row : rows) {
        poll(l);
        offsets.push_back(links.size());
        auto ref = [&](K kind, Text token) {
            limit(links.size() >= l.links);
            auto i = resolve(kind, token);
            links.push_back(i);
            return i;
        };
        // Temporal links must be reciprocal and strictly ordered within the
        // same owner. Semantic references do not have this constraint.
        auto chain = [&](const auto &current, auto compatible) {
            using T = std::decay_t<decltype(current)>;
            auto edge = [&](Text token, bool next) {
                if (token.empty()) {
                    return;
                }
                auto &other = std::get<T>(rows[ref(row.kind, token)].payload);
                require((next ? other.chain.prev : other.chain.next) == row.token, row,
                        "reciprocal chain");
                require(next ? compatible(current, other) : compatible(other, current), row,
                        "chain order or owner");
            };
            edge(current.chain.prev, false);
            edge(current.chain.next, true);
        };
        switch (row.kind) {
        case K::scene: {
            auto &s = std::get<Scene>(row.payload);
            ref(K::log, s.log);
            ref(K::sample, s.first);
            ref(K::sample, s.last);
            break;
        }
        case K::sample: {
            auto &s = std::get<Sample>(row.payload);
            ++membership[ref(K::scene, s.scene)];
            chain(s, [](auto &a, auto &b) { return a.scene == b.scene && a.tick < b.tick; });
            break;
        }
        case K::sample_data: {
            auto &d = std::get<Data>(row.payload);
            auto sid = ref(K::sample, d.sample);
            auto &c = std::get<Calibration>(rows[ref(K::calibrated_sensor, d.calibration)].payload);
            ref(K::ego_pose, d.ego);
            if (d.keyframe) {
                require(cameras.emplace(sid, resolve(K::sensor, c.sensor)).second, row,
                        "duplicate keyframe");
            }
            if (sensor(c.sensor).modality == "camera") {
                require(d.width && d.height, row, "camera dimensions");
            }
            chain(d, [&](auto &a, auto &b) {
                return a.tick < b.tick && sample(a.sample).scene == sample(b.sample).scene &&
                       calibration(a.calibration).sensor == calibration(b.calibration).sensor;
            });
            break;
        }
        case K::calibrated_sensor: {
            auto &c = std::get<Calibration>(row.payload);
            auto &s = std::get<Sensor>(rows[ref(K::sensor, c.sensor)].payload);
            require((s.modality == "camera") == c.intrinsic.has_value(), row, "intrinsic modality");
            break;
        }
        case K::instance: {
            auto &i = std::get<Instance>(row.payload);
            ref(K::category, i.category);
            ref(K::sample_annotation, i.first);
            ref(K::sample_annotation, i.last);
            break;
        }
        case K::sample_annotation: {
            auto &a = std::get<Annotation>(row.payload);
            auto owner = ref(K::instance, a.instance);
            ++membership[owner];
            require(objects.emplace(owner, ref(K::sample, a.sample)).second, row,
                    "duplicate instance observation");
            if (!a.visibility.empty()) {
                ref(K::visibility, a.visibility);
            }
            std::set<Text> seen;
            for (auto &key : a.attributes) {
                require(seen.insert(key).second, row, "duplicate attribute");
                ref(K::attribute, key);
            }
            chain(a, [&](auto &a, auto &b) {
                auto &x = sample(a.sample);
                auto &y = sample(b.sample);
                return a.instance == b.instance && x.scene == y.scene && x.tick < y.tick;
            });
            break;
        }
        case K::map:
            for (auto &log : std::get<Map>(row.payload).logs) {
                ref(K::log, log);
            }
            break;
        case K::lidarseg:
        case K::panoptic: {
            auto i = ref(K::sample_data, std::get<PointFile>(row.payload).observation);
            auto &d = std::get<Data>(rows[i].payload);
            require(d.keyframe && sensor(calibration(d.calibration).sensor).modality == "lidar",
                    row, "point label source");
            require(sidecars.emplace(row.kind, i).second, row, "duplicate point file");
            // A label file references category indices, not only table tokens.
            // Link the vocabulary once per table instead of per point file.
            require(!categories.empty(), row, "missing indexed categories");
            break;
        }
        default:
            break;
        }
    }
    offsets.push_back(links.size());
    // Strict tick order excludes cycles. One head, one tail and the declared
    // cardinality exclude disconnected subchains without traversing them again.
    for (size_t i = 0; i < rows.size(); ++i) {
        poll(l);
        auto &row = rows[i];
        auto member = [&](auto &value, auto &parent) {
            require((value.chain.prev.empty()) == (row.token == parent.first) &&
                        (value.chain.next.empty()) == (row.token == parent.last),
                    row, "chain endpoints");
        };
        if (auto s = std::get_if<Sample>(&row.payload)) {
            member(*s, std::get<Scene>(rows[resolve(K::scene, s->scene)].payload));
        }
        if (auto a = std::get_if<Annotation>(&row.payload)) {
            member(*a, std::get<Instance>(rows[resolve(K::instance, a->instance)].payload));
        }
        if (auto s = std::get_if<Scene>(&row.payload)) {
            require(s->count && membership[i] == s->count, row, "scene count");
        }
        if (auto a = std::get_if<Instance>(&row.payload)) {
            require(a->count && membership[i] == a->count, row, "instance count");
        }
    }
}
} // namespace didpix::fmt::nus::detail
