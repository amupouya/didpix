#include <didpix/apps/playground/spatial.hpp>

#include <algorithm>
#include <cmath>

namespace didpix::apps::playground {

namespace {

bool inside(geo::Point3 p, std::span<const geo::Plane> planes) {
    for (auto &[origin, n] : planes) {
        long double distance = (static_cast<long double>(p.x) - origin.x) * n.x +
                               (static_cast<long double>(p.y) - origin.y) * n.y +
                               (static_cast<long double>(p.z) - origin.z) * n.z;
        if (!std::isfinite(distance)) {
            throw std::range_error("Invalid plane distance");
        }
        if (distance > 0) {
            return false;
        }
    }
    return true;
}

} // namespace

Spatial spatial(pipe::Spatial motion, std::span<const geo::Point3> points,
                std::span<const pipe::Label> labels, std::span<const geo::Pose> cameras,
                std::span<const geo::Plane> planes, data::Limits limits) {
    limits.check(points.size());
    limits.check(labels.size());
    limits.check(cameras.size());
    limits.check(planes.size());
    if (planes.size() > 64) {
        throw std::length_error("Too many clipping planes");
    }
    for (auto &[p, n] : planes) {
        if (!std::isfinite(p.x) || !std::isfinite(p.y) || !std::isfinite(p.z) ||
            !std::isfinite(n.x) || !std::isfinite(n.y) || !std::isfinite(n.z) ||
            (!n.x && !n.y && !n.z)) {
            throw std::invalid_argument("Invalid clipping plane");
        }
    }
    limits.emit(labels.size());
    limits.emit(cameras.size());
    size_t bytes = 0;
    limits.charge(bytes, labels.size(), sizeof(pipe::Derived));
    limits.charge(bytes, cameras.size(), sizeof(geo::Pose));
    limits.charge(bytes, std::min(points.size(), limits.output),
                  sizeof(geo::Point3) + sizeof(size_t));
    Spatial out{motion, {}, {}, {}, {}};
    out.points.reserve(std::min(points.size(), limits.output));
    out.source_rows.reserve(out.points.capacity());
    out.labels.reserve(labels.size());
    out.cameras.reserve(cameras.size());
    std::array<geo::Point3, 512> block;
    if (points.empty()) {
        pipe::move_points(motion, {}, {}, limits.stop);
    }
    for (size_t start = 0; start < points.size();) {
        auto n = std::min(block.size(), points.size() - start);
        pipe::move_points(motion, points.subspan(start, n), std::span(block).first(n), limits.stop);
        for (size_t i = 0; i < n; ++i) {
            if (!inside(block[i], planes)) {
                continue;
            }
            limits.emit(out.points.size() + 1);
            out.points.push_back(block[i]);
            out.source_rows.push_back(start + i);
        }
        start += n;
    }
    for (auto &l : labels) {
        out.labels.push_back(pipe::label_pose(l, motion.step.pose, {.stop = limits.stop}));
    }
    for (auto &c : cameras) {
        limits.check();
        out.cameras.push_back(pipe::camera_pose(motion, c));
    }
    return out;
}

Cloud::Cloud(std::span<const scene::Sweep> sweeps, geo::Grid3 grid, size_t limit,
             std::stop_token stop)
    : rows_(pipe::thin(sweeps, grid, limit, stop)) {}

std::span<const scene::Ref> Cloud::members(size_t row) const & {
    if (row >= rows_.points.size()) {
        throw std::out_of_range("Unknown cloud representative");
    }
    auto first = rows_.offsets[row];
    return std::span(rows_.contributors).subspan(first, rows_.offsets[row + 1] - first);
}

} // namespace didpix::apps::playground
