#pragma once

#include <didpix/fmt/voc.hpp>
#include <system_error>

namespace didpix::fmt::voc::detail {

inline void poll(const Limits &limits) {
    if (limits.stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}

inline void limit(bool exceeded) {
    if (exceeded) {
        throw std::length_error("VOC resource limit");
    }
}

// VOC coordinates refer to a single image plane, even when the image has multiple channels.
inline void frame(mask::Shape shape) {
    if (shape.depth != 1 || !shape.width || !shape.height) {
        throw Invalid("size");
    }
}

std::string xml(const Document &d, std::span<const Box> boxes, const Limits &limits);

} // namespace didpix::fmt::voc::detail
