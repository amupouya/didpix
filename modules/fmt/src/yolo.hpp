#pragma once
#include <didpix/fmt/yolo.hpp>
#include <system_error>
namespace didpix::fmt::yolo::detail {
inline void poll(std::stop_token stop) {
    if (stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}
inline void limit(bool exceeded) {
    if (exceeded) {
        throw std::length_error("YOLO dataset limit");
    }
}
[[nodiscard]] std::string path(std::string_view name);
void validate(const Manifest &m, const Limits &l);
} // namespace didpix::fmt::yolo::detail
