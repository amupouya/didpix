#pragma once

/// @file
/// @brief Allocation-free payload checks for compact tensor storage.

#include <didpix/tensor/layout.hpp>

namespace didpix::tensor {
struct CompactSize {
    std::size_t elements;

    /// Checked byte count, including scalar and empty tensor cases.
    [[nodiscard]] std::size_t bytes(DType type) const;
};

/// Apply the same rank, element and stride limits as a compact Layout.
/// The extents are borrowed only for this call.
[[nodiscard]] CompactSize compact_size(std::span<const std::size_t> shape,
                                       Order order = Order::row);
} // namespace didpix::tensor
