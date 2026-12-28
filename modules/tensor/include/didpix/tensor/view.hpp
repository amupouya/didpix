#pragma once
#include <didpix/tensor/layout.hpp>
#include <functional>
#include <stop_token>
#include <type_traits>

namespace didpix::tensor {
/// Synchronous byte borrow. No alignment or typed-object lifetime is assumed.
/// Storage must outlive the view and all derived views. Strides and origin
/// count elements. Writable layouts must satisfy buf's separation contract.
template <class Byte> class BasicView {
    static_assert(std::is_same_v<std::remove_const_t<Byte>, std::byte>);

  public:
    BasicView(std::span<Byte> storage, DType type, Layout layout);
    [[nodiscard]] const Layout &layout() const & noexcept { return layout_; }
    const Layout &layout() const && = delete;
    [[nodiscard]] DType dtype() const noexcept { return type_; }
    [[nodiscard]] std::span<Byte> storage() const noexcept { return storage_; }
    [[nodiscard]] std::span<const std::byte> footprint() const noexcept { return footprint_; }
    [[nodiscard]] std::span<Byte> flat() const;
    [[nodiscard]] std::span<Byte> at(std::span<const std::size_t> index) const;
    [[nodiscard]] BasicView rebind(Layout layout) const;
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
    Tensor(DType type, Shape shape, std::size_t max_bytes, Order order = Order::row);
    [[nodiscard]] View read() const &;
    View read() const && = delete;
    [[nodiscard]] Writable write() &;

  private:
    DType type_;
    Layout layout_;
    std::vector<std::byte> storage_;
};

/// Reject mismatched shapes and intersecting physical envelopes before writing.
void check_output(const View &source, const Writable &dest);
void checkpoint(const std::stop_token &stop);

/// Logical row-major traversal in bounded runs. Offsets and signed steps
/// use element units. Each callback receives at most 16384 logical pairs.
/// Use with validated views only. A callback must not rebind the views.
struct Block {
    std::size_t first, count, a, b;
    std::ptrdiff_t da, db;
};
using BlockSink = std::function<void(Block)>;
void blocks(const View &a, const View &b, const BlockSink &sink, const std::stop_token &stop = {});
void blocks(const View &a, const Writable &b, const BlockSink &sink,
            const std::stop_token &stop = {});
} // namespace didpix::tensor
