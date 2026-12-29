#pragma once
#include <didpix/fmt/tf.hpp>
#include <system_error>
namespace didpix::fmt::tf::detail {
inline void poll(const Limits &l) {
    if (l.shard.stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}
inline void limit(bool exceeded) {
    if (exceeded) {
        throw std::length_error("TensorFlow feature limit");
    }
}
inline void kind(Kind k) {
    if (k != Kind::example && k != Kind::sequence) {
        throw Invalid("payload type");
    }
}
void validate(const Schema &schema);
} // namespace didpix::fmt::tf::detail
