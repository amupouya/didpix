#include <didpix/apps/explorer/preview.hpp>
#include <algorithm>
#include <tuple>

namespace didpix::apps::explorer {

std::vector<Voxel> cloud(const Link &link, const scene::Preview &source,
                         std::span<const std::size_t> visible, data::Limits limits) {
    limits.emit(visible.size());
    std::size_t bytes = 0;
    limits.charge(bytes, visible.size(), sizeof(Voxel));
    limits.charge(bytes, link.views.size(), sizeof(scene::Source));

    // One sensor can have multiple sweeps. Match the complete source triplet.
    auto key = [](const scene::Source &s) { return std::tuple{s.scene, s.sensor, s.sample}; };
    std::vector<scene::Source> allowed;
    allowed.reserve(link.views.size());
    for (const auto &view : link.views) {
        if (view.sample == link.sample.key && view.slot.modality == data::Modality::cloud &&
            view.slot.state == data::Availability::available && view.slot.source) {
            allowed.push_back(*view.slot.source);
        }
    }
    std::ranges::sort(allowed, {}, key);

    std::vector<Voxel> result;
    result.reserve(visible.size());
    std::size_t examined = 0;
    for (auto group : visible) {
        auto points = source.members(group);
        if (points.size() > limits.rows - examined) {
            throw std::length_error("Visible cloud point limit");
        }
        examined += points.size();
        for (const auto &point : points) {
            limits.check();
            if (!std::ranges::binary_search(allowed, key(point.ref.source), {}, key)) {
                throw std::invalid_argument("Unlinked cloud sweep");
            }
        }
        result.push_back({points.front(), group, points.size()});
    }
    return result;
}

} // namespace didpix::apps::explorer
