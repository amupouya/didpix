#pragma once

/// @file
/// @brief Zero-copy transformations of tensor shape, origin and strides.

#include <didpix/tensor/layout.hpp>
#include <optional>

namespace didpix::tensor {

/// Python-style half-open range. An omitted stop on a reversed axis is
/// before index zero, distinct from an explicit -1.
struct Range {
    std::optional<std::ptrdiff_t> start = {}, stop = {};
    std::ptrdiff_t step = 1;
};

/// Metadata only. Bind the result with view.rebind(). Axes may be negative.
[[nodiscard]] Layout slice(const Layout &input, std::ptrdiff_t dim, Range range);

/// Fix one coordinate and remove its axis from the result.
[[nodiscard]] Layout select(const Layout &input, std::ptrdiff_t dim, std::ptrdiff_t index);

/// Traverse the chosen axis in reverse without moving data.
[[nodiscard]] Layout flip(const Layout &input, std::ptrdiff_t dim);

/// Specify the source axis for each output axis exactly once.
[[nodiscard]] Layout permute(const Layout &input, std::span<const std::ptrdiff_t> order);

/// Swap two axes, defaulting to the last two.
[[nodiscard]] Layout transpose(const Layout &input, std::ptrdiff_t first = -2,
                               std::ptrdiff_t second = -1);

/// Insert an axis of length one at the requested position.
[[nodiscard]] Layout expand(const Layout &input, std::ptrdiff_t dim);

/// Remove singleton axes, optionally restricting removal to one axis.
[[nodiscard]] Layout squeeze(const Layout &input, std::optional<std::ptrdiff_t> dim = {});

/// Align trailing dimensions and reject incompatible non-singleton extents.
[[nodiscard]] Shape broadcast_shape(const Shape &a, const Shape &b);

/// Expanded axes alias and require a read-only view.
[[nodiscard]] Layout broadcast(const Layout &input, Shape shape);

/// Preserve row-major logical order, including compatible signed-stride
/// groups. Throws invalid_argument if packing is required.
[[nodiscard]] Layout reshape(const Layout &input, Shape shape);

} // namespace didpix::tensor
