#include <didpix/apps/annotator/spatial.hpp>
#include <algorithm>
#include <cmath>

namespace didpix::apps::annotator {

namespace {

void calibrated(const Camera &camera) {
    if (!camera.observation.sample || !camera.alignment || !camera.optics) {
        throw std::invalid_argument("Missing camera observation or calibration");
    }
    auto frame = camera.alignment->pose.target();
    if (frame.hand != geo::Hand::right || frame.meters_per_unit != 1) {
        throw std::invalid_argument("Expected a metric camera frame");
    }
}

const geo::Cuboid &check(const ann::Attachment &box, const Camera &camera) {
    if (box.space.kind != ann::SpaceKind::physical || !box.space.frame ||
        !std::holds_alternative<geo::Cuboid>(box.geometry) ||
        camera.observation.key.object != box.object || camera.observation.key.landmark ||
        (box.space.view && box.space.view->scene != camera.observation.key.scene)) {
        throw std::invalid_argument("Unrelated object or physical space");
    }
    if (camera.alignment &&
        (camera.alignment->pose.source() != *box.space.frame ||
         (box.space.calibration && *box.space.calibration != camera.alignment->from_version))) {
        throw std::invalid_argument("Source calibration mismatch");
    }
    return std::get<geo::Cuboid>(box.geometry);
}

} // namespace

ann::Selection select(const ann::Elements &source, ann::Element kind, scene::Source view,
                      std::span<const scene::Ref> selected, size_t limit) {
    if (selected.empty()) {
        throw std::invalid_argument("Empty element selection");
    }
    if (selected.size() > limit) {
        throw std::length_error("Element budget exceeded");
    }
    ann::Selection result{kind, {}};
    result.ids.reserve(selected.size());
    for (auto ref : selected) {
        if (ref.source != view || !source.contains(ref, kind)) {
            throw std::invalid_argument("Unrelated source element");
        }
        result.ids.push_back(ref.index);
    }
    std::ranges::sort(result.ids);
    auto duplicates = std::ranges::unique(result.ids);
    result.ids.erase(duplicates.begin(), duplicates.end());
    return result;
}

std::vector<Projection> project(const ann::Attachment &box, std::span<const Camera> views,
                                size_t limit, std::stop_token stop) {
    if (views.size() > limit) {
        throw std::length_error("View budget exceeded");
    }
    if (!ann::validate(box, {box.space}) || !std::holds_alternative<geo::Cuboid>(box.geometry)) {
        throw std::invalid_argument("Expected cuboid");
    }
    auto &value = std::get<geo::Cuboid>(box.geometry);
    auto corners = geo::corners(value);
    std::array<geo::Point3, 9> positions;
    std::ranges::copy(corners, positions.begin());
    positions.back() = value.center;
    std::vector<Projection> result;
    result.reserve(views.size());
    for (auto &camera : views) {
        mask::checkpoint(stop);
        check(box, camera);
        auto row = camera.observation;
        row.projection.reset();
        std::optional<std::array<scene::Projection, 8>> outline;
        std::optional<scene::Id> version;
        if (row.sample && camera.alignment && camera.optics) {
            calibrated(camera);
            std::array<scene::Projection, 9> projected;
            scene::project(*camera.optics, camera.alignment->pose, positions, projected);
            std::copy_n(projected.begin(), 8, outline.emplace().begin());
            version = camera.alignment->to_version;
            row.projection = ann::Evidence{projected.back().status, *version};
        }
        result.push_back({row, ann::resolve(row, version), outline});
    }
    return result;
}

geo::Point3 lift(const Camera &camera, geo::Point2 pixel, double depth) {
    calibrated(camera);
    if (!std::isfinite(depth) || depth <= 0) {
        throw std::invalid_argument("Expected positive camera depth");
    }
    auto local = camera.optics->camera.back_project(pixel, depth);
    return geo::inverse(camera.alignment->pose).apply(local);
}

geo::Cuboid reposition(const ann::Attachment &box, const Camera &camera, geo::Point2 pixel,
                       std::optional<double> depth) {
    auto value = check(box, camera);
    (void)geo::volume(value);
    calibrated(camera);
    if (!depth) {
        depth = camera.alignment->pose.apply(value.center).z;
    }
    value.center = lift(camera, pixel, *depth);
    return value;
}

} // namespace didpix::apps::annotator
