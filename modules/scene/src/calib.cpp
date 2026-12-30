#include <didpix/scene/calib.hpp>
#include <didpix/buf/access.hpp>
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

namespace didpix::scene {

namespace {

void extent(geo::Extent2 size) {
    if (!size.width || !size.height) {
        throw std::invalid_argument("Empty camera extent");
    }
}

void metric(geo::Frame frame) {
    if (frame.hand != geo::Hand::right || frame.meters_per_unit != 1) {
        throw std::invalid_argument("Expected metric camera frame");
    }
}

auto start(const Calibration &calibration) {
    return std::pair(calibration.segment, calibration.begin);
}

auto instant(const Key &k) {
    return std::pair(k.segment, k.time);
}

} // namespace

Optics Optics::transformed(const geo::Map2 &centers, geo::Extent2 output) const {
    extent(size);
    extent(output);
    return {camera.transformed(centers), output};
}

History::History(Sensor sensor, std::vector<Calibration> versions)
    : sensor_(sensor), versions_(std::move(versions)) {
    validate(sensor);
    std::ranges::sort(versions_, {}, start);
    std::vector<Id> ids;
    ids.reserve(versions_.size());
    const Calibration *previous = nullptr;
    for (const auto &v : versions_) {
        if (v.begin >= v.end || v.to_rig.source() != sensor.frame ||
            v.to_rig.target() != versions_.front().to_rig.target()) {
            throw std::invalid_argument("Inconsistent calibration");
        }
        if (previous && previous->segment == v.segment && previous->end > v.begin) {
            throw std::invalid_argument("Overlapping calibration intervals");
        }
        if (v.optics) {
            extent(v.optics->size);
            metric(sensor.frame);
        }
        ids.push_back(v.version);
        previous = &v;
    }
    std::ranges::sort(ids);
    if (std::ranges::adjacent_find(ids) != ids.end()) {
        throw std::invalid_argument("Duplicate calibration version");
    }
}

const Calibration *History::at(Id segment, Time time, std::optional<Id> version) const & {
    auto it = std::ranges::upper_bound(versions_, std::pair(segment, time), {}, start);
    if (it == versions_.begin()) {
        return nullptr;
    }
    --it;
    return it->segment == segment && time < it->end && (!version || *version == it->version)
               ? &*it
               : nullptr;
}

Trajectory::Trajectory(Id scene, std::vector<Key> keys) : scene_(scene), keys_(std::move(keys)) {
    std::ranges::sort(keys_, {}, instant);
    for (std::size_t i = 1; i < keys_.size(); ++i) {
        const auto &a = keys_[i - 1];
        const auto &b = keys_[i];
        if (instant(a) == instant(b) || a.rig_to_world.source() != b.rig_to_world.source() ||
            a.rig_to_world.target() != b.rig_to_world.target()) {
            throw std::invalid_argument("Inconsistent pose keys");
        }
    }
}

std::optional<geo::Pose> Trajectory::at(Id segment, Time t, std::uint64_t limit) const {
    auto it = std::ranges::lower_bound(keys_, std::pair(segment, t), {}, instant);
    if (it == keys_.end() || it->segment != segment) {
        return {};
    }
    if (it->time == t) {
        return it->rig_to_world;
    }
    if (it == keys_.begin() || (it - 1)->segment != segment) {
        return {};
    }
    const auto &a = *(it - 1);
    const auto length = gap(a.time, it->time);
    if (length > limit) {
        return {};
    }
    // Subtract epoch times in integers before converting the small deltas.
    return geo::interpolate(a.rig_to_world, it->rig_to_world, 0, static_cast<double>(length),
                            static_cast<double>(gap(a.time, t)));
}

std::optional<Alignment> align(const History &from, Sample sample, const History &to, Sample b,
                               const Trajectory *motion, std::uint64_t limit) {
    if (from.sensor().scene != to.sensor().scene ||
        (motion && motion->scene() != from.sensor().scene)) {
        throw std::invalid_argument("Scene mismatch");
    }
    if (sample.segment != b.segment || !sample.available || !b.available) {
        return {};
    }
    const auto t = from.sensor().clock.stamp(sample.tick), u = to.sensor().clock.stamp(b.tick);
    const auto *first = from.at(sample.segment, t, sample.calibration);
    const auto *second = to.at(b.segment, u, b.calibration);
    if (!first || !second) {
        return {};
    }
    auto x = first->to_rig, y = second->to_rig;
    if (motion) {
        auto p = motion->at(sample.segment, t, limit), q = motion->at(b.segment, u, limit);
        if (!p || !q) {
            return {};
        }
        x = geo::then(x, *p);
        y = geo::then(y, *q);
    }
    return Alignment{geo::then(x, geo::inverse(y)), first->version, second->version};
}

namespace {

// Keep camera-space classification independent of the source record layout.
// Batch callers write pixels directly. Review can retain the same point's Z.
void classify(const Optics &optics, geo::Point3 local, Projection &image) {
    if (local.z <= 0) {
        image = {Sight::behind, {}};
        return;
    }
    const auto p = optics.camera.project(local);
    if (!p) {
        image = {Sight::horizon, {}};
        return;
    }
    const bool visible = p->x >= -.5 && p->y >= -.5 && p->x < optics.size.width - .5 &&
                         p->y < optics.size.height - .5;
    image = {visible ? Sight::visible : Sight::outside, p};
}

} // namespace

void project(const Optics &optics, const geo::Pose &pose, std::span<const geo::Point3> points,
             std::span<Projection> out, geo::Presence valid) {
    extent(optics.size);
    metric(pose.target());
    buf::check_batch(points, out);
    geo::check_presence(valid, points.size());
    buf::disjoint(valid, out);
    for (std::size_t i = 0; i < points.size(); ++i) {
        if (!geo::present(valid, i)) {
            out[i] = {Sight::missing, {}};
            continue;
        }
        if (!geo::finite(points[i])) {
            out[i] = {Sight::nonfinite, {}};
            continue;
        }
        classify(optics, pose.apply(points[i]), out[i]);
    }
}

Projector::Projector(const Optics &optics, const geo::Pose &pose) : optics_(optics), pose_(pose) {
    extent(optics.size);
    metric(pose.target());
}

CameraPoint Projector::operator()(geo::Point3 point) const {
    if (!geo::finite(point)) {
        return {{Sight::nonfinite, {}}, std::numeric_limits<double>::quiet_NaN()};
    }
    const auto local = pose_.apply(point);
    CameraPoint result;
    result.depth_m = local.z;
    classify(optics_, local, result.image);
    return result;
}

} // namespace didpix::scene
