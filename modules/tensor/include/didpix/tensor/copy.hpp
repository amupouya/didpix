#pragma once

/// @file
/// @brief Logical copies between tensor layouts with independent physical strides.

#include <didpix/tensor/view.hpp>

namespace didpix::tensor {

/// Out-of-place logical copy. Requires identical shapes and dtypes and
/// disjoint storage envelopes. Never reads or writes row padding.
/// Cancellation may leave a partially written destination.
void copy(const View &source, const Writable &dest, const std::stop_token &stop = {});

/// Materialize in the requested physical order without changing axis meaning.
[[nodiscard]] Tensor pack(const View &source, std::size_t max_bytes, Order order = Order::row,
                          const std::stop_token &stop = {});

} // namespace didpix::tensor
