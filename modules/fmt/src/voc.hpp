#pragma once
#include <didpix/fmt/voc.hpp>
#include <system_error>
namespace didpix::fmt::voc::detail {
inline void poll(const Limits &l) {
    if (l.stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}
inline void limit(bool exceeded) {
    if (exceeded) {
        throw std::length_error("VOC resource limit");
    }
}
inline void frame(mask::Shape s) {
    if (s.depth != 1 || !s.width || !s.height) {
        throw Invalid("size");
    }
}
std::string xml(const Document &d, std::span<const Box> boxes, const Limits &l);
} // namespace didpix::fmt::voc::detail
