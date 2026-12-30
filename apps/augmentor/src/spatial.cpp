#include <didpix/apps/augmentor/spatial.hpp>

namespace didpix::apps::augmentor {

pipe::Spatial motion(pipe::Scope scope, pipe::Origin calibration, Motion m) {
    pipe::Sampler random(scope);
    auto draw = [&](Interval r) { return random.real(r.low, r.high); };
    auto rotation = geo::axis_angle(m.axis, draw(m.radians));
    geo::Pose pose(m.from, m.to, rotation, {draw(m.x_m), draw(m.y_m), draw(m.z_m)});
    pipe::Spatial result{m.mode, {scope.stage, calibration, pose}};
    pipe::move_points(result, {}, {});
    return result;
}

Spatial spatial(const pipe::Spatial &transform, pipe::Origin calibration,
                std::span<const geo::Point3> points, std::span<const pipe::Label> labels,
                std::span<const View> views, data::Limits limits) {
    if (transform.step.calibration != calibration) {
        throw std::invalid_argument("Calibration changed");
    }
    size_t bytes = 0;
    auto charge = [&](size_t n, size_t width) {
        limits.check(n);
        limits.emit(n);
        limits.charge(bytes, n, width);
    };
    charge(points.size(), sizeof(geo::Point3));
    charge(labels.size(), sizeof(pipe::Derived));
    charge(views.size(), sizeof(Camera));
    Spatial result{transform, {}, {}, {}};
    result.points.resize(points.size());
    pipe::move_points(transform, points, result.points, limits.stop);
    result.labels.reserve(labels.size());
    for (auto &l : labels) {
        limits.check();
        result.labels.push_back(pipe::label_pose(l, transform.step.pose, {.stop = limits.stop}));
    }
    result.cameras.reserve(views.size());
    for (auto &view : views) {
        limits.check();
        auto &camera = result.cameras.emplace_back(view.camera);
        camera.world_to_sensor = pipe::camera_pose(transform, camera.world_to_sensor);
        for (auto &map : view.maps) {
            limits.check();
            camera.optics = pipe::camera_image(camera.optics, map.placement);
        }
    }
    return result;
}

} // namespace didpix::apps::augmentor
