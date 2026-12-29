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

namespace {

using K = Kind;

// The index owns the adjacency list. These uniqueness and membership checks
// live only for the duration of validation.
struct LinkChecks {
    Index &index;
    const Limits &limits;
    std::set<std::pair<size_t, size_t>> cameras, objects;
    std::set<std::pair<K, size_t>> sidecars;
    std::map<size_t, size_t> membership;

    LinkChecks(Index &index, const Limits &limits) : index(index), limits(limits) {}

    size_t link(K kind, Text token) {
        limit(index.links.size() >= limits.links);
        const auto target = index.resolve(kind, token);
        index.links.push_back(target);
        return target;
    }

    template <class T>
    const T &lookup(K kind, Text token) const {
        return std::get<T>(index.rows[index.resolve(kind, token)].payload);
    }

    const Sample &sample(Text token) const { return lookup<Sample>(K::sample, token); }

    const Calibration &calibration(Text token) const {
        return lookup<Calibration>(K::calibrated_sensor, token);
    }

    // Only temporal edges require a reciprocal link, a common owner and
    // increasing timestamps. Check both directions in chronological order.
    template <class T, class Compatible>
    void chain(const Row &row, const T &current, Compatible compatible) {
        auto edge = [&](Text token, bool next) {
            if (token.empty()) {
                return;
            }
            const auto &other = std::get<T>(index.rows[link(row.kind, token)].payload);
            require((next ? other.chain.prev : other.chain.next) == row.token, row,
                    "reciprocal chain");
            require(next ? compatible(current, other) : compatible(other, current), row,
                    "chain order or owner");
        };
        edge(current.chain.prev, false);
        edge(current.chain.next, true);
    }

    void observation(const Row &row, const Data &data) {
        const auto sample_id = link(K::sample, data.sample);
        const auto source = link(K::calibrated_sensor, data.calibration);
        const auto &calib = std::get<Calibration>(index.rows[source].payload);
        link(K::ego_pose, data.ego);
        const auto sensor_id = index.resolve(K::sensor, calib.sensor);
        if (data.keyframe) {
            require(cameras.emplace(sample_id, sensor_id).second, row, "duplicate keyframe");
        }
        const auto &sensor = std::get<Sensor>(index.rows[sensor_id].payload);
        if (sensor.modality == "camera") {
            require(data.width && data.height, row, "camera dimensions");
        }
        chain(row, data, [&](const Data &a, const Data &b) {
            return a.tick < b.tick && sample(a.sample).scene == sample(b.sample).scene &&
                   calibration(a.calibration).sensor == calibration(b.calibration).sensor;
        });
    }

    void annotation(const Row &row, const Annotation &value) {
        const auto owner = link(K::instance, value.instance);
        ++membership[owner];
        require(objects.emplace(owner, link(K::sample, value.sample)).second, row,
                "duplicate instance observation");
        if (!value.visibility.empty()) {
            link(K::visibility, value.visibility);
        }
        std::set<Text> seen;
        for (const auto &key : value.attributes) {
            require(seen.insert(key).second, row, "duplicate attribute");
            link(K::attribute, key);
        }
        chain(row, value, [&](const Annotation &a, const Annotation &b) {
            const auto &first = sample(a.sample);
            const auto &second = sample(b.sample);
            return a.instance == b.instance && first.scene == second.scene &&
                   first.tick < second.tick;
        });
    }

    void point_file(const Row &row, const PointFile &file) {
        const auto source = link(K::sample_data, file.observation);
        const auto &data = std::get<Data>(index.rows[source].payload);
        require(data.keyframe &&
                    lookup<Sensor>(K::sensor, calibration(data.calibration).sensor).modality ==
                        "lidar",
                row, "point label source");
        require(sidecars.emplace(row.kind, source).second, row, "duplicate point file");
        // Label files refer to category indices. The vocabulary is shared by the table.
        require(!index.categories.empty(), row, "missing indexed categories");
    }

    void connect(const Row &row) {
        switch (row.kind) {
        case K::scene: {
            const auto &scene = std::get<Scene>(row.payload);
            link(K::log, scene.log);
            link(K::sample, scene.first);
            link(K::sample, scene.last);
            break;
        }
        case K::sample: {
            const auto &value = std::get<Sample>(row.payload);
            ++membership[link(K::scene, value.scene)];
            chain(row, value, [](const Sample &a, const Sample &b) {
                return a.scene == b.scene && a.tick < b.tick;
            });
            break;
        }
        case K::sample_data:
            return observation(row, std::get<Data>(row.payload));
        case K::calibrated_sensor: {
            const auto &calib = std::get<Calibration>(row.payload);
            const auto sensor_id = link(K::sensor, calib.sensor);
            const auto &sensor = std::get<Sensor>(index.rows[sensor_id].payload);
            require((sensor.modality == "camera") == calib.intrinsic.has_value(), row,
                    "intrinsic modality");
            break;
        }
        case K::instance: {
            const auto &instance = std::get<Instance>(row.payload);
            link(K::category, instance.category);
            link(K::sample_annotation, instance.first);
            link(K::sample_annotation, instance.last);
            break;
        }
        case K::sample_annotation:
            return annotation(row, std::get<Annotation>(row.payload));
        case K::map:
            for (const auto &log : std::get<Map>(row.payload).logs) {
                link(K::log, log);
            }
            break;
        case K::lidarseg:
        case K::panoptic:
            return point_file(row, std::get<PointFile>(row.payload));
        default:
            break;
        }
    }

    // Strict tick order excludes cycles. One head, one tail and the declared
    // cardinality exclude disconnected subchains without another traversal.
    void check_membership(size_t id) {
        const auto &row = index.rows[id];
        auto endpoints = [&](const auto &value, const auto &parent) {
            require((value.chain.prev.empty()) == (row.token == parent.first) &&
                        (value.chain.next.empty()) == (row.token == parent.last),
                    row, "chain endpoints");
        };
        if (const auto value = std::get_if<Sample>(&row.payload)) {
            endpoints(*value, lookup<Scene>(K::scene, value->scene));
        } else if (const auto label = std::get_if<Annotation>(&row.payload)) {
            endpoints(*label, lookup<Instance>(K::instance, label->instance));
        } else if (const auto scene = std::get_if<Scene>(&row.payload)) {
            require(scene->count && membership[id] == scene->count, row, "scene count");
        } else if (const auto instance = std::get_if<Instance>(&row.payload)) {
            require(instance->count && membership[id] == instance->count, row, "instance count");
        }
    }
};

} // namespace

void Index::validate(const Limits &limits) {
    LinkChecks checks(*this, limits);
    offsets.reserve(rows.size() + 1);
    for (const auto &row : rows) {
        poll(limits);
        offsets.push_back(links.size());
        checks.connect(row);
    }
    offsets.push_back(links.size());

    // Parents may precede their children, so counts are final only after all links exist.
    for (size_t i = 0; i < rows.size(); ++i) {
        poll(limits);
        checks.check_membership(i);
    }
}

} // namespace didpix::fmt::nus::detail
