#include <didpix/apps/augmentor/dropout.hpp>

#include <algorithm>

namespace didpix::apps::augmentor {

namespace {
void probability(double p) {
    if (!(p >= 0 && p <= 1)) {
        throw std::invalid_argument("Invalid probability");
    }
}
} // namespace

SensorDrop dropout(const scene::Rig &rig, pipe::Scope scope, double p, std::stop_token stop) {
    probability(p);
    pipe::Sampler random(scope, {.stop = stop});
    SensorDrop result{{}, scope, {}};
    for (auto &stream : rig.streams()) {
        result.scene = stream.sensor().scene;
        result.sensors.push_back(stream.sensor().id);
    }
    std::ranges::sort(result.sensors);
    std::erase_if(result.sensors, [&](auto) { return !random.gate(p); });
    return result;
}

std::vector<pipe::Observation> observe(const scene::Rig &rig, std::span<const scene::Query> queries,
                                       const SensorDrop &choice, size_t slots,
                                       std::stop_token stop) {
    if (!rig.streams().empty() && choice.scene != rig.streams().front().sensor().scene) {
        throw std::invalid_argument("Incompatible sensor scene");
    }
    return pipe::synchronize(rig, queries, choice.sensors, slots, stop);
}

Density density(const scene::Sweep &sweep, pipe::Scope scope, double keep, size_t limit,
                std::stop_token stop) {
    probability(keep);
    if (sweep.points.size() > limit) {
        throw std::length_error("Point budget exceeded");
    }
    pipe::Sampler random(scope, {.stop = stop});
    Density out{scope, sweep.attributes.get().source(), {}, {}, {}, {}};
    out.before = scene::scan(
        {&sweep, 1}, nullptr,
        [&](std::span<const scene::Point> block) {
            for (auto &point : block) {
                if (random.gate(keep)) {
                    out.points.push_back(point);
                    out.retained.push_back(point.ref.index);
                } else {
                    out.removed.push_back(point.ref.index);
                }
            }
        },
        stop);
    std::ranges::sort(out.retained);
    return out;
}

pipe::Derived selection(const Density &result, const pipe::Label &label, pipe::Origin origin,
                        pipe::LabelLimits limits) {
    auto points = std::get_if<ann::Selection>(&label.shape.geometry);
    if (!points || points->kind != ann::Element::point || label.shape.space.view != result.source) {
        throw std::invalid_argument("Expected point IDs from the sampled sweep");
    }
    return pipe::label_selection(label, origin, result.retained, limits);
}

} // namespace didpix::apps::augmentor
