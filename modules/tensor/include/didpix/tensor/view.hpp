#pragma once

/// @file
/// @brief Checked tensor borrows, owned storage and bounded element traversal.

#include <didpix/tensor/layout.hpp>
#include <functional>
#include <stop_token>
#include <type_traits>

namespace didpix::tensor {

/// Synchronous byte borrow. No alignment or typed-object lifetime is assumed.
/// Storage must outlive the view and all derived views. Strides and origin
/// count elements. Writable layouts must satisfy buf's separation contract.
template <class Byte>
class BasicView {
    static_assert(std::is_same_v<std::remove_const_t<Byte>, std::byte>);

public:
    /// Verify that every reachable element lies inside the supplied bytes.
    BasicView(std::span<Byte> storage, DType type, Layout layout);

    [[nodiscard]] const Layout &layout() const & noexcept { return layout_; }

    const Layout &layout() const && = delete;

    [[nodiscard]] DType dtype() const noexcept { return type_; }

    /// Return the entire backing span, including unused prefixes and padding.
    [[nodiscard]] std::span<Byte> storage() const noexcept { return storage_; }

    /// Return the byte envelope of reachable elements, including internal gaps.
    [[nodiscard]] std::span<const std::byte> footprint() const noexcept { return footprint_; }

    /// Borrow the logical payload as bytes. Requires compact row-major storage.
    [[nodiscard]] std::span<Byte> flat() const;

    /// Borrow the bytes of one element at checked logical coordinates.
    [[nodiscard]] std::span<Byte> at(std::span<const std::size_t> index) const;

    /// Check a different layout against the same backing storage and type.
    [[nodiscard]] BasicView rebind(Layout layout) const;

    /// Drop write access while retaining the same layout and storage.
    [[nodiscard]] BasicView<const std::byte> read() const;

private:
    std::span<Byte> storage_;
    DType type_;
    Layout layout_;
    std::span<const std::byte> footprint_;
};

using View = BasicView<const std::byte>;
using Writable = BasicView<std::byte>;

/// Compact, value-initialized owned storage. Copying an owner copies its data.
/// A move or reassignment invalidates borrows. No views from temporaries.
class Tensor {
public:
    /// Check the payload against max_bytes before allocating storage.
    Tensor(DType type, Shape shape, std::size_t max_bytes, Order order = Order::row);

    /// Borrow a read-only view over the tensor's current allocation.
    [[nodiscard]] View read() const &;
    View read() const && = delete;

    /// Borrow writable storage. Keep the tensor alive and its allocation stable.
    [[nodiscard]] Writable write() &;

private:
    DType type_;
    Layout layout_;
    std::vector<std::byte> storage_;
};

/// Reject mismatched shapes and intersecting physical envelopes before writing.
void check_output(const View &source, const Writable &dest);

/// Throw on a stop request at a bounded work boundary.
void checkpoint(const std::stop_token &stop);

/// Logical row-major traversal in bounded runs. Offsets and signed steps
/// use element units. Each callback receives at most 16384 logical pairs.
/// Use with validated views only. A callback must not rebind the views.
struct Block {
    std::size_t first, count, a, b;
    std::ptrdiff_t da, db;
};

/// Consume one pair of strided ranges synchronously.
using BlockSink = std::function<void(Block)>;

/// Traverse corresponding elements of two read-only views.
void blocks(const View &a, const View &b, const BlockSink &sink, const std::stop_token &stop = {});

/// Traverse corresponding source and destination elements in logical order.
void blocks(const View &a, const Writable &b, const BlockSink &sink,
            const std::stop_token &stop = {});

} // namespace didpix::tensor
