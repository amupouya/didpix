#pragma once

#include <didpix/pipe/labels.hpp>
#include <system_error>

namespace didpix::pipe::detail {

inline void check(const LabelLimits &limits, size_t vertices = 0) {
    if (limits.stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
    if (vertices > limits.vertices) {
        throw std::length_error("Label vertex budget exceeded");
    }
}

// Track the original version even when no geometry survives.
inline Derived derived(const Label &label) {
    const auto &shape = label.shape;
    return {{{label.origin, shape.object, shape.id, shape.version, label.category, label.anchor}}};
}

inline geo::XYXY support(const Placement &placement) {
    return placement.target.value_or(
        geo::XYXY{0, 0, double(placement.output.width), double(placement.output.height)});
}

} // namespace didpix::pipe::detail
