#pragma once

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace didpix::tensor {

/// Native byte order. Boolean storage is one byte (0 or 1).
enum class DType : std::uint8_t {
    boolean,
    u8,
    i8,
    u16,
    i16,
    u32,
    i32,
    u64,
    i64,
    f16,
    bf16,
    f32,
    f64
};

enum class Order : std::uint8_t { row, column };

using Shape = std::vector<std::size_t>;
using Strides = std::vector<std::ptrdiff_t>;
inline constexpr std::size_t max_rank = 64;

[[nodiscard]] std::size_t width(DType type);

/// Resolve a possibly negative axis. Rank zero has no axes.
[[nodiscard]] std::size_t axis(std::ptrdiff_t index, std::size_t rank);

/// Match a concrete shape against a signature. Only -1 is a wildcard.
[[nodiscard]] bool matches(std::span<const std::size_t> shape,
                           std::span<const std::int64_t> signature);

/// Resolve at most one -1 from the element count. Reject ambiguous zero products.
[[nodiscard]] Shape infer(std::span<const std::int64_t> dims, std::size_t count);

/// Immutable metadata in elements. An empty shape denotes a scalar.
/// Layout construction checks logical size. A View checks physical bounds.
class Layout {
public:
    explicit Layout(Shape shape, Order order = Order::row);
    Layout(Shape shape, Strides strides, std::size_t origin = 0);
    [[nodiscard]] const Shape &shape() const & noexcept { return shape_; }
    const Shape &shape() const && = delete;
    [[nodiscard]] const Strides &strides() const & noexcept { return strides_; }
    const Strides &strides() const && = delete;
    [[nodiscard]] std::size_t rank() const noexcept { return shape_.size(); }
    [[nodiscard]] std::size_t size() const noexcept { return size_; }
    [[nodiscard]] std::size_t origin() const noexcept { return origin_; }
    [[nodiscard]] std::size_t bytes(DType type) const;
    [[nodiscard]] bool compact(Order order = Order::row) const;

    /// Checked storage index, even when the descriptor has no backing view.
    [[nodiscard]] std::size_t offset(std::span<const std::size_t> coordinates) const;
    bool operator==(const Layout &) const = default;

private:
    Shape shape_;
    Strides strides_;
    std::size_t origin_ = 0, size_;
};

} // namespace didpix::tensor
