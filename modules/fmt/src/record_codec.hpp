#pragma once

#include <didpix/fmt/record.hpp>
#include <crc32c/crc32c.h>
#include <zlib.h>
#include <array>
#include <bit>
#include <system_error>

namespace didpix::fmt::record::detail {

using Block = std::array<std::byte, 32768>;

inline void poll(const Limits &limits) {
    if (limits.stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}

inline void limit(bool exceeded) {
    if (exceeded) {
        throw std::length_error("TFRecord limit exceeded");
    }
}

inline int window(Compression c) {
    if (c == Compression::gzip) {
        return MAX_WBITS + 16;
    }
    if (c == Compression::zlib) {
        return MAX_WBITS;
    }
    throw std::invalid_argument("Unknown TFRecord compression");
}

inline uint32_t extend(uint32_t crc, Bytes data) {
    if (data.empty()) {
        return crc;
    }
    return crc32c::Extend(crc, reinterpret_cast<const uint8_t *>(data.data()), data.size());
}

// TFRecord stores a rotated, biased CRC32C for both length and payload. The checksum covers the
// unmasked bytes.
inline uint32_t masked(uint32_t crc) {
    return std::rotr(crc, 15) + 0xa282ead8u;
}

} // namespace didpix::fmt::record::detail
