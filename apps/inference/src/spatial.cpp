#include <didpix/apps/inference/spatial.hpp>
#include <algorithm>

namespace didpix::apps::inference {

std::vector<Observation> spatial(const scene::Rig &rig, std::span<const scene::Query> queries,
                                 size_t limit, std::stop_token stop) {
    const auto streams = rig.streams();
    if (streams.empty()) {
        throw std::invalid_argument("No scene sensors");
    }
    if (queries.size() > limit / streams.size()) {
        throw std::length_error("Scene window limit");
    }
    std::vector<Observation> result;
    result.reserve(queries.size() * streams.size());
    // Keep complete rigs together. One provider call validates the whole
    // chunk, with bounded scratch even for long recordings.
    const auto sensors = streams.size();
    const auto capacity = std::min(queries.size(), std::max<size_t>(1, 1024 / sensors));
    std::vector<scene::Match> matches(capacity * sensors);
    while (!queries.empty()) {
        const auto chunk = queries.first(std::min(capacity, queries.size()));
        auto active = std::span(matches).first(chunk.size() * sensors);
        rig.sync(chunk, active, stop);
        for (const auto &q : chunk) {
            for (const auto &m : active.first(sensors)) {
                const auto state = m.record        ? Availability::ready
                                   : m.distance_ns ? Availability::time_gap
                                                   : Availability::missing;
                result.push_back({streams.front().sensor().scene, q, m, state});
            }
            active = active.subspan(sensors);
        }
        queries = queries.subspan(chunk.size());
    }
    return result;
}

std::optional<Mapped> map_boxes(predict::Matrix rows, const predict::Classes &classes,
                                predict::Anchor anchor, const Observation &from,
                                const scene::History &source, const Observation &to,
                                const scene::History &target, const scene::Trajectory *motion,
                                uint64_t max_gap_ns, size_t limit, std::stop_token stop) {
    if (from.scene != to.scene || from.scene != source.sensor().scene ||
        to.scene != target.sensor().scene || from.match.sensor != source.sensor().id ||
        to.match.sensor != target.sensor().id || from.query.segment != to.query.segment ||
        from.query.time != to.query.time) {
        throw std::invalid_argument("Unrelated sensor observations");
    }
    if (!from.match.record || !to.match.record) {
        return {};
    }
    const auto &a = from.match.record->sample, &b = to.match.record->sample;
    if (a.segment != from.query.segment || b.segment != to.query.segment ||
        source.sensor().clock.stamp(a.tick) != from.match.record->time ||
        target.sensor().clock.stamp(b.tick) != to.match.record->time) {
        throw std::invalid_argument("Changed sensor clock or segment");
    }
    auto alignment = scene::align(source, a, target, b, motion, max_gap_ns);
    if (!alignment) {
        return {};
    }
    return Mapped{{from.scene, from.match.sensor, a.id},
                  {to.scene, to.match.sensor, b.id},
                  *alignment,
                  predict::volumes(rows, classes, alignment->pose, anchor, limit, stop)};
}

} // namespace didpix::apps::inference
