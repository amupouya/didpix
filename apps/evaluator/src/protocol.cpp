#include <didpix/apps/evaluator/protocol.hpp>

#include <algorithm>
#include <cmath>

namespace didpix::apps::evaluator {

Units Protocol::units() const noexcept {
    switch (geometry) {
    case Geometry::volume:
    case Geometry::bird_eye:
        return Units::frame;
    case Geometry::mask:
    case Geometry::voxels:
        return Units::cells;
    default:
        return Units::pixels;
    }
}

bool Protocol::accepts(eval::Id label) const noexcept {
    return std::ranges::binary_search(classes, label);
}

void Protocol::validate() const {
    if (classes.empty() || !std::ranges::is_sorted(classes) ||
        std::ranges::adjacent_find(classes) != classes.end()) {
        throw std::invalid_argument("Expected a strictly increasing class vocabulary");
    }
    eval::check_unit(matching.confidence);
    eval::check_unit(matching.overlap);
    if (!matching.overlap || !matching.max_detections ||
        (matching.ties != eval::Tie::input && matching.ties != eval::Tie::identity) ||
        (interpolation != eval::Interpolation::all_points &&
         interpolation != eval::Interpolation::recall_101) ||
        geometry < Geometry::box || geometry > Geometry::voxels || visibility < Visibility::all ||
        visibility > Visibility::known) {
        throw std::invalid_argument("Unsupported evaluation policy");
    }
    if ((units() == Units::frame) != frame.has_value() ||
        (frame && (!(frame->meters_per_unit > 0) || !std::isfinite(frame->meters_per_unit) ||
                   (frame->hand != geo::Hand::left && frame->hand != geo::Hand::right)))) {
        throw std::invalid_argument("Expected a valid physical frame for cuboid evaluation only");
    }
}

} // namespace didpix::apps::evaluator
