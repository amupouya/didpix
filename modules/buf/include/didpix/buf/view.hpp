#pragma once

/// @file
/// @brief Fixed-rank views over caller-owned, strided host memory.

#include <didpix/buf/size.hpp>

#include <array>
#include <type_traits>
#include <utility>

namespace didpix::buf {

/// Check a host byte range before passing it to a typed consumer. Alignment must
/// be a nonzero power of two. Empty requests need no aligned address.
/// This checks storage only. The caller must establish object lifetime separately.
/// @throws std::length_error for insufficient capacity.
/// @throws std::invalid_argument for an invalid alignment or misaligned address.
void check_storage(std::span<const std::byte> storage, std::size_t required,
                   std::size_t alignment = 1);

namespace detail {
struct Layout {
    std::size_t count, first, extent;
    bool contiguous;
};

// Avoid negating the most negative signed stride.
constexpr std::size_t magnitude(std::ptrdiff_t step) {
    return step < 0 ? static_cast<std::size_t>(-(step + 1)) + 1 : static_cast<std::size_t>(step);
}

Layout inspect(std::span<const std::size_t> shape, std::span<const std::ptrdiff_t> strides,
               std::size_t origin, std::size_t capacity, bool writable);

} // namespace detail

/// Fixed-rank, zero-copy view of live host objects. Shape, signed strides and
/// origin are in elements. Origin is the storage index of logical index zero.
/// A negative stride walks toward the beginning of the supplied span.
/// Use View<const T, N> for read-only access, including broadcast layouts.
/// A writable layout must separate the envelopes of faster axes at every step.
/// @throws std::invalid_argument for unsupported writable aliasing.
/// @throws std::length_error for insufficient storage, std::overflow_error for size overflow.
template <class T, std::size_t Rank>
class View {
public:
    /// Logical extent of each axis in elements.
    using Shape = std::array<std::size_t, Rank>;

    /// Signed change in element position along each axis.
    using Strides = std::array<std::ptrdiff_t, Rank>;

    /// Borrow a compact row-major sequence starting at the first element.
    template <class U, std::size_t N>
        requires std::is_convertible_v<U (*)[], T (*)[]>
    explicit View(std::span<U, N> storage, Shape shape)
        : storage_(storage), shape_(shape), strides_{}, origin_(0), layout_{0, 0, 0, true} {
        for (auto extent : shape) {
            if (!extent) {
                return;
            }
        }
        std::size_t pitch = 1;
        for (std::size_t i = Rank; i > 0; --i) {
            if (!std::in_range<std::ptrdiff_t>(pitch)) {
                throw std::overflow_error("Stride exceeds ptrdiff_t");
            }
            strides_[i - 1] = static_cast<std::ptrdiff_t>(pitch);
            pitch = mul(pitch, shape[i - 1]);
        }
        if (pitch > storage.size()) {
            throw std::length_error("View extends beyond storage");
        }
        layout_ = {pitch, 0, pitch, true};
    }

    /// Borrow an explicit layout. Only the metadata is copied.
    template <class U, std::size_t N>
        requires std::is_convertible_v<U (*)[], T (*)[]>
    View(std::span<U, N> storage, Shape shape, Strides strides, std::size_t origin = 0)
        : storage_(storage), shape_(shape), strides_(strides), origin_(origin),
          layout_(detail::inspect(shape_, strides_, origin, storage.size(), !std::is_const_v<T>)) {}

    [[nodiscard]] Shape shape() const noexcept { return shape_; }

    [[nodiscard]] Strides strides() const noexcept { return strides_; }

    [[nodiscard]] std::size_t size() const noexcept { return layout_.count; }

    [[nodiscard]] bool contiguous() const noexcept { return layout_.contiguous; }

    /// The smallest enclosing storage interval, including padding. For conservative
    /// alias checks only. Padding is not part of the logical element sequence.
    [[nodiscard]] std::span<const T> footprint() const noexcept {
        return storage_.subspan(layout_.first, layout_.extent);
    }

    /// Return the original logical sequence without packing or allocating.
    /// @throws std::invalid_argument unless the sequence is forward row-major.
    [[nodiscard]] std::span<T> flat() const {
        if (!contiguous()) {
            throw std::invalid_argument("View is not contiguous in row-major order");
        }
        return storage_.subspan(origin_, size());
    }

    /// Checked logical access. Construction proved all in-range offsets fit.
    /// @throws std::out_of_range for an index outside the logical shape.
    [[nodiscard]] T &at(const Shape &index) const {
        if (!size()) {
            throw std::out_of_range("Cannot index an empty view");
        }
        std::size_t offset = origin_;
        for (std::size_t i = 0; i < Rank; ++i) {
            if (index[i] >= shape_[i]) {
                throw std::out_of_range("View index outside shape");
            }
            const auto delta = index[i] * detail::magnitude(strides_[i]);
            if (strides_[i] < 0) {
                offset -= delta;
            } else {
                offset += delta;
            }
        }
        return storage_[offset];
    }

private:
    std::span<T> storage_;
    Shape shape_;
    Strides strides_;
    std::size_t origin_;
    detail::Layout layout_;
};

} // namespace didpix::buf
