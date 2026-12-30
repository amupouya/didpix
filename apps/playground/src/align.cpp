#include <didpix/apps/playground/align.hpp>

namespace didpix::apps::playground {

std::optional<Alignment> align(pipe::SensorSample source, pipe::SensorSample target,
                               const scene::Trajectory *trajectory, std::uint64_t gap_ns) {
    if (!source.sample.available || !target.sample.available) {
        return {};
    }
    auto link = pipe::camera_link(source, target, trajectory, gap_ns);
    if (!link) {
        return {};
    }
    auto time = source.history.sensor().clock.stamp(source.sample.tick);
    auto calibration = source.history.at(source.sample.segment, time, link->alignment.from_version);
    if (!calibration) {
        return {};
    }
    return Alignment{*link, calibration->optics};
}

Alignment adapt(Alignment a, scene::Source observation, const Result &result) {
    if (observation != a.link.target) {
        throw std::invalid_argument("Different target observation");
    }
    for (auto &stage : result.records()) {
        if (stage.placement) {
            a.link.camera = pipe::camera_image(a.link.camera, *stage.placement);
        }
    }
    auto size = a.link.camera.size;
    if (size.width != static_cast<unsigned>(result.spec().width) ||
        size.height != static_cast<unsigned>(result.spec().height)) {
        throw std::invalid_argument("Incompatible camera and image");
    }
    return a;
}

Projections project(const Alignment &a, std::span<const geo::Point3> points, geo::Presence valid,
                    data::Limits limits) {
    limits.check(points.size());
    limits.emit(points.size());
    size_t bytes = 0;
    limits.charge(bytes, points.size(), sizeof(scene::Projection));
    Projections out;
    out.points.resize(points.size());
    pipe::project(a.link, points, out.points, valid, limits.stop);
    for (auto &p : out.points) {
        switch (p.status) {
        case scene::Sight::visible:
            ++out.visible;
            break;
        case scene::Sight::behind:
            ++out.behind;
            break;
        case scene::Sight::outside:
            ++out.outside;
            break;
        case scene::Sight::missing:
            ++out.missing;
            break;
        case scene::Sight::horizon:
            ++out.horizon;
            break;
        case scene::Sight::nonfinite:
            ++out.nonfinite;
            break;
        }
    }
    return out;
}

Depth register_depth(const Alignment &a, const scene::Depth &depth, data::Limits limits) {
    if (!a.source || depth.source != a.link.source) {
        throw std::invalid_argument("Missing source optics or stale depth");
    }
    auto size = a.link.camera.size;
    size_t bytes = 0;
    limits.charge(bytes, size.width, size.height);
    auto count = bytes;
    bytes = 0;
    limits.check(count);
    limits.emit(count);
    limits.charge(bytes, count, sizeof(std::optional<scene::Registered>));
    Depth out{size, {}, {}};
    out.pixels.resize(count);
    out.coverage = pipe::align_depth(a.link, depth, *a.source, out.pixels, limits.stop);
    return out;
}

} // namespace didpix::apps::playground
