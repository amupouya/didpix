#include <didpix/apps/annotator/pose.hpp>
#include <cmath>
#include <stdexcept>

namespace didpix::apps::annotator {

Pose pose(const ann::Skeleton &skeleton, std::span<const Joint> joints,
          std::optional<double> width) {
    if (width && (!std::isfinite(*width) || *width <= 0)) {
        throw std::invalid_argument("Invalid mirror width");
    }
    auto points = skeleton.points();
    if (joints.size() > points.size()) {
        throw std::invalid_argument("Too many joints");
    }
    std::vector<const Joint *> by_id(points.size());
    for (auto &joint : joints) {
        auto slot = skeleton.index(joint.id);
        if (!slot || by_id[*slot] || joint.visibility > ann::Visibility::lost ||
            (joint.visibility == ann::Visibility::visible && !joint.point)) {
            throw std::invalid_argument("Invalid joint observation");
        }
        by_id[*slot] = &joint;
    }
    Pose result;
    for (size_t i = 0; i < points.size(); ++i) {
        const auto &target = points[i];
        auto source = by_id[width ? skeleton.flip()[i] : i];
        if (target.required && (!source || !source->point)) {
            result.missing.push_back(target.id);
        }
        if (!source) {
            continue;
        }
        auto value = *source;
        value.id = target.id;
        if (value.point) {
            auto &p = *value.point;
            if (width) {
                p.x = *width - p.x;
            }
            if (!std::isfinite(p.x) || !std::isfinite(p.y)) {
                throw std::invalid_argument("Nonfinite joint");
            }
            result.geometry.push_back({target.id, p});
        }
        result.observations.push_back(value);
    }
    return result;
}

} // namespace didpix::apps::annotator
