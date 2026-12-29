#include "labels.hpp"
#include <didpix/geo/warp.hpp>
#include <algorithm>

namespace didpix::pipe {

Derived label_pose(const Label &label, const geo::Pose &pose, LabelLimits limits) {
    detail::check(limits);
    const auto &shape = label.shape;
    if (!limits.shapes || shape.space.kind != ann::SpaceKind::physical ||
        shape.space.frame != pose.source()) {
        throw std::invalid_argument("Incompatible physical annotation");
    }
    auto result = detail::derived(label);
    if (const auto box = std::get_if<geo::Cuboid>(&shape.geometry)) {
        result.geometry = geo::warp(pose, *box);
    } else if (const auto local = std::get_if<geo::Pose>(&shape.geometry)) {
        result.geometry = geo::then(*local, pose);
    } else if (const auto joints = std::get_if<ann::Joints3>(&shape.geometry)) {
        detail::check(limits, joints->size());
        ann::Joints3 moved;
        moved.reserve(joints->size());
        for (const auto &joint : *joints) {
            detail::check(limits);
            moved.push_back({joint.id, pose.apply(joint.point)});
        }
        result.geometry = std::move(moved);
    } else {
        throw std::invalid_argument("Unsupported physical annotation");
    }
    // Changing a frame alone gives no evidence of visibility in any camera.
    return result;
}

Derived label_selection(const Label &label, Origin origin, std::span<const uint64_t> retained,
                        LabelLimits limits) {
    detail::check(limits, retained.size());
    const auto selection = std::get_if<ann::Selection>(&label.shape.geometry);
    if (!selection || label.origin != origin || !limits.shapes) {
        throw std::invalid_argument("Selection source mismatch");
    }
    detail::check(limits, selection->ids.size());
    auto result = detail::derived(label);
    if (selection->ids.empty()) {
        return result;
    }
    // A sorted merge is independent of the numerical range of sparse element IDs.
    auto strict = [](auto &&ids) {
        return std::ranges::adjacent_find(ids, std::greater_equal<>{}) == ids.end();
    };
    if (!strict(selection->ids) || !strict(retained)) {
        throw std::invalid_argument("Expected strictly ordered element IDs");
    }
    ann::Selection kept{selection->kind, {}};
    kept.ids.reserve(std::min(retained.size(), selection->ids.size()));
    std::ranges::set_intersection(selection->ids, retained, std::back_inserter(kept.ids));
    result.evidence.size = double(kept.ids.size());
    result.evidence.visibility = double(kept.ids.size()) / selection->ids.size();
    if (!kept.ids.empty()) {
        result.geometry = std::move(kept);
    }
    return result;
}

} // namespace didpix::pipe
