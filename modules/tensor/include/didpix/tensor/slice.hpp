#pragma once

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
[[nodiscard]] Layout select(const Layout &input, std::ptrdiff_t dim, std::ptrdiff_t index);
[[nodiscard]] Layout flip(const Layout &input, std::ptrdiff_t dim);
[[nodiscard]] Layout permute(const Layout &input, std::span<const std::ptrdiff_t> order);
[[nodiscard]] Layout transpose(const Layout &input, std::ptrdiff_t first = -2,
                               std::ptrdiff_t second = -1);
[[nodiscard]] Layout expand(const Layout &input, std::ptrdiff_t dim);
[[nodiscard]] Layout squeeze(const Layout &input, std::optional<std::ptrdiff_t> dim = {});
[[nodiscard]] Shape broadcast_shape(const Shape &a, const Shape &b);

/// Expanded axes alias and require a read-only view.
[[nodiscard]] Layout broadcast(const Layout &input, Shape shape);

/// Preserve row-major logical order, including compatible signed-stride
/// groups. Throws invalid_argument if packing is required.
[[nodiscard]] Layout reshape(const Layout &input, Shape shape);

} // namespace didpix::tensor
