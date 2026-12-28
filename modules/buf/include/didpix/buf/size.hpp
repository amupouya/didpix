#pragma once

/// @file
/// @brief Checked size arithmetic for element counts and byte ranges.

#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>

namespace didpix::buf {

/// Checked size arithmetic throws std::overflow_error instead of wrapping.
[[nodiscard]] constexpr std::size_t add(std::size_t a, std::size_t b) {
    if (b > std::numeric_limits<std::size_t>::max() - a) {
        throw std::overflow_error("Size addition overflow");
    }
    return a + b;
}

/// A zero factor always gives zero, including for a maximal other factor.
[[nodiscard]] constexpr std::size_t mul(std::size_t a, std::size_t b) {
    if (a && b > std::numeric_limits<std::size_t>::max() / a) {
        throw std::overflow_error("Size multiplication overflow");
    }
    return a * b;
}

/// Exact storage in bytes for count adjacent objects of T.
template <class T> [[nodiscard]] constexpr std::size_t bytes(std::size_t count) {
    return mul(count, sizeof(T));
}

/// Product of the extents. A scalar has one element and a zero axis empties the shape.
[[nodiscard]] std::size_t elements(std::span<const std::size_t> shape);

/// Round up to a nonzero power of two. Invalid alignment throws std::invalid_argument.
[[nodiscard]] std::size_t align_up(std::size_t offset, std::size_t alignment);

/// Borrow [offset, offset + count) in elements. An empty suffix at size() is valid.
/// @throws std::out_of_range if either endpoint lies outside storage.
template <class T, std::size_t N>
[[nodiscard]] constexpr std::span<T> slice(std::span<T, N> storage, std::size_t offset,
                                           std::size_t count) {
    if (offset > storage.size() || count > storage.size() - offset) {
        throw std::out_of_range("Buffer slice outside storage");
    }
    return storage.subspan(offset, count);
}

} // namespace didpix::buf
