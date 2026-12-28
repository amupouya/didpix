#pragma once

/// @file
/// @brief Access checks and aliasing rules for borrowed host storage.

#include <cstddef>
#include <functional>
#include <span>
#include <stdexcept>
#include <type_traits>

namespace didpix::buf {

/// Test physical intersection, even for spans with different element types.
/// Empty spans and adjacent half-open intervals share no bytes. For a strided
/// view, pass footprint() to conservatively include any gaps in the test.
template <class A, std::size_t M, class B, std::size_t N>
[[nodiscard]] bool overlaps(std::span<A, M> a, std::span<B, N> b) noexcept {
    if (a.empty() || b.empty()) {
        return false;
    }
    // Form each end in its own array. std::less provides a total order even
    // when the two pointers come from unrelated allocations.
    const std::less<const void *> before;
    return before(a.data(), b.data() + b.size()) && before(b.data(), a.data() + a.size());
}

/// @throws std::invalid_argument if the storage ranges overlap.
template <class A, std::size_t M, class B, std::size_t N>
void disjoint(std::span<A, M> a, std::span<B, N> b) {
    if (overlaps(a, b)) {
        throw std::invalid_argument("Buffer ranges overlap");
    }
}

/// Limit a writable destination to a requested number of elements. No bytes
/// are written. Pass the returned prefix to alias checks and the producer.
/// @throws std::length_error if the destination cannot hold the result.
template <class T, std::size_t N>
    requires(!std::is_const_v<T>)
[[nodiscard]] std::span<T> output(std::span<T, N> storage, std::size_t count) {
    if (count > storage.size()) {
        throw std::length_error("Insufficient output capacity");
    }
    return storage.first(count);
}

/// Check an exact, out-of-place row mapping. Check each input against the
/// output independently, allowing multiple readers of the same input.
/// @throws std::invalid_argument for a row-count mismatch or shared bytes.
template <class In, std::size_t M, class Out, std::size_t N>
    requires(!std::is_const_v<Out>)
void check_batch(std::span<In, M> input, std::span<Out, N> result) {
    if (input.size() != result.size()) {
        throw std::invalid_argument("Mismatched batch lengths");
    }
    disjoint(input, result);
}

} // namespace didpix::buf
