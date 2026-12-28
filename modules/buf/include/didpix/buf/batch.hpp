#pragma once

/// @file
/// @brief Batch sizing and aligned workspace limits.

#include <cstddef>
#include <span>

namespace didpix::buf {

/// Simultaneous caps for one batch. The caller accounts for all live storage
/// that belongs to the budget, including any workspace alignment padding.
struct Limits {
    std::size_t rows;
    std::size_t bytes;
};

/// Largest N <= remaining within both limits and fixed + N * per_row bytes.
/// Zero remaining rows require no batch. A zero per-row cost still obeys the
/// row cap and fixed overhead. Positive work always makes progress or throws.
/// @throws std::length_error if even one row cannot fit.
[[nodiscard]] std::size_t batch_size(std::size_t remaining, Limits limits, std::size_t per_row,
                                     std::size_t fixed = 0);

/// Sufficient capacity in bytes for an arbitrary starting address. A known
/// aligned address can use exactly payload bytes. Zero payload needs no space.
/// @throws std::overflow_error if the worst-case size is unrepresentable.
/// @throws std::invalid_argument unless alignment is a nonzero power of two.
[[nodiscard]] std::size_t workspace_size(std::size_t payload, std::size_t alignment);

/// Locate an aligned payload in existing scratch storage. No allocation, writes,
/// or object construction. The returned span borrows the caller's storage.
/// @throws std::length_error if the padding and payload do not fit.
/// @throws std::invalid_argument unless alignment is a nonzero power of two.
[[nodiscard]] std::span<std::byte> workspace(std::span<std::byte> storage, std::size_t payload,
                                             std::size_t alignment);

} // namespace didpix::buf
