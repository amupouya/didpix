#include <didpix/pipe/spatial.hpp>
#include <didpix/buf/access.hpp>
#include <didpix/tensor/view.hpp>
#include <algorithm>
#include <unordered_set>

namespace didpix::pipe {

scene::Optics camera_image(const scene::Optics &camera, const Placement &placement) {
    if (camera.size.width != placement.input.width ||
        camera.size.height != placement.input.height) {
        throw std::invalid_argument("Camera dimensions do not match placement");
    }
    // Camera coordinates put the center of the first pixel at (0,0).
    const auto edges = geo::then(geo::translate({.5, .5}), placement.map);
    return camera.transformed(geo::then(edges, geo::translate({-.5, -.5})), placement.output);
}

std::vector<Observation> synchronize(const scene::Rig &rig, std::span<const scene::Query> queries,
                                     std::span<const scene::Id> dropped, size_t max_slots,
                                     std::stop_token stop) {
    tensor::checkpoint(stop);
    const auto streams = rig.streams();
    if (!streams.empty() && queries.size() > max_slots / streams.size()) {
        throw std::length_error("Sensor slot budget exceeded");
    }
    if (dropped.size() > streams.size()) {
        throw std::invalid_argument("Too many dropped sensors");
    }
    std::unordered_set<scene::Id> excluded(dropped.begin(), dropped.end());
    size_t matched = 0;
    for (const auto &stream : streams) {
        matched += excluded.contains(stream.sensor().id);
    }
    if (matched != dropped.size()) {
        throw std::invalid_argument("Unknown or repeated dropped sensor");
    }

    std::vector<Observation> observations;
    observations.reserve(queries.size() * streams.size());
    for (const auto &query : queries) {
        for (const auto &stream : streams) {
            tensor::checkpoint(stop);
            const auto match = scene::match(stream, query);
            auto state = Availability::missing;
            if (match.record) {
                state = excluded.contains(match.sensor) ? Availability::dropped
                                                        : Availability::observed;
            }
            observations.push_back({match, state});
        }
    }
    return observations;
}

std::optional<CameraLink> camera_link(SensorSample source, SensorSample target,
                                      const scene::Trajectory *trajectory, uint64_t max_gap_ns) {
    const auto alignment = scene::align(source.history, source.sample, target.history,
                                        target.sample, trajectory, max_gap_ns);
    if (!alignment) {
        return {};
    }
    const auto from = source.history.sensor();
    const auto to = target.history.sensor();
    const auto time = to.clock.stamp(target.sample.tick);
    const auto calibration = target.history.at(target.sample.segment, time, alignment->to_version);
    if (!calibration || !calibration->optics) {
        throw std::invalid_argument("Target has no camera model");
    }
    return CameraLink{{from.scene, from.id, source.sample.id},
                      {to.scene, to.id, target.sample.id},
                      *alignment,
                      *calibration->optics};
}

void project(const CameraLink &link, std::span<const geo::Point3> points,
             std::span<scene::Projection> output, geo::Presence valid, std::stop_token stop) {
    tensor::checkpoint(stop);
    buf::check_batch(points, output);
    buf::disjoint(valid, output);
    geo::check_presence(valid, points.size());
    while (!points.empty()) {
        tensor::checkpoint(stop);
        const auto count = std::min<size_t>(4096, points.size());
        const auto flags = valid.empty() ? valid : valid.first(count);
        scene::project(link.camera, link.alignment.pose, points.first(count), output.first(count),
                       flags);
        points = points.subspan(count);
        output = output.subspan(count);
        if (!valid.empty()) {
            valid = valid.subspan(count);
        }
    }
}

scene::Registration align_depth(const CameraLink &link, const scene::Depth &depth,
                                const scene::Optics &source,
                                std::span<std::optional<scene::Registered>> output,
                                std::stop_token stop) {
    if (depth.source != link.source) {
        throw std::invalid_argument("Depth from a different observation");
    }
    return scene::register_depth(depth, source, link.alignment.pose, link.camera, output, stop);
}

} // namespace didpix::pipe
