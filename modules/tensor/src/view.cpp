#include <didpix/tensor/view.hpp>
#include <didpix/buf/access.hpp>
#include <didpix/buf/view.hpp>
#include <algorithm>
#include <utility>

namespace didpix::tensor {

namespace {

// One byte of the validation span represents one logical storage slot.
// No payload is touched. Singleton padding lets the fixed-rank buf contract
// validate dynamic ranks without duplicating its stride and alias proofs.
template <std::size_t N, class Byte>
std::span<const std::byte> envelope(std::span<Byte> data, const Layout &layout, std::size_t item) {
    typename buf::View<Byte, N>::Shape shape;
    shape.fill(1);
    typename buf::View<Byte, N>::Strides strides{};
    std::ranges::copy(layout.shape(), shape.begin());
    std::ranges::copy(layout.strides(), strides.begin());
    const buf::View<Byte, N> slots(data.first(data.size() / item), shape, strides, layout.origin());
    const auto range = slots.footprint();
    if (range.empty()) {
        return data.subspan(layout.origin() * item, 0);
    }
    const auto first = static_cast<std::size_t>(range.data() - data.data());
    return data.subspan(first * item, range.size() * item);
}

} // namespace

template <class Byte>
BasicView<Byte>::BasicView(std::span<Byte> storage, DType type, Layout layout)
    : storage_(storage), type_(type), layout_(std::move(layout)) {
    const auto item = width(type);
    const auto rank = layout_.rank();
    if (rank <= 4) {
        footprint_ = envelope<4>(storage, layout_, item);
    } else if (rank <= 8) {
        footprint_ = envelope<8>(storage, layout_, item);
    } else if (rank <= 16) {
        footprint_ = envelope<16>(storage, layout_, item);
    } else {
        footprint_ = envelope<max_rank>(storage, layout_, item);
    }
}

template <class Byte>
std::span<Byte> BasicView<Byte>::flat() const {
    if (!layout_.compact()) {
        throw std::invalid_argument("Expected row-major tensor");
    }
    return storage_.subspan(layout_.origin() * width(type_), layout_.bytes(type_));
}

template <class Byte>
std::span<Byte> BasicView<Byte>::at(std::span<const std::size_t> index) const {
    const auto item = width(type_);
    return storage_.subspan(layout_.offset(index) * item, item);
}

template <class Byte>
BasicView<Byte> BasicView<Byte>::rebind(Layout layout) const {
    return {storage_, type_, std::move(layout)};
}

template <class Byte>
View BasicView<Byte>::read() const {
    return {storage_, type_, layout_};
}

template class BasicView<std::byte>;
template class BasicView<const std::byte>;

Tensor::Tensor(DType type, Shape shape, std::size_t max_bytes, Order order)
    : type_(type), layout_(std::move(shape), order) {
    const auto n = layout_.bytes(type);
    if (n > max_bytes) {
        throw std::length_error("Tensor byte budget exceeded");
    }
    storage_.resize(n);
}

View Tensor::read() const & {
    return {storage_, type_, layout_};
}

Writable Tensor::write() & {
    return {storage_, type_, layout_};
}

void check_output(const View &a, const Writable &b) {
    if (a.layout().shape() != b.layout().shape()) {
        throw std::invalid_argument("Tensor shape mismatch");
    }
    buf::disjoint(a.footprint(), b.footprint());
}

void checkpoint(const std::stop_token &stop) {
    if (stop.stop_requested()) {
        throw std::runtime_error("Tensor operation cancelled");
    }
}

namespace {

void walk(const Layout &a, const Layout &b, const BlockSink &sink, const std::stop_token &stop) {
    checkpoint(stop);
    if (!sink || a.shape() != b.shape()) {
        throw std::invalid_argument("Invalid paired traversal");
    }
    if (!a.size()) {
        return;
    }
    // Fold the longest common arithmetic progression in logical order.
    // An outer axis joins a run of L elements iff its step is L times
    // the inner step on both sides. A singleton never advances either view.
    auto outer = a.rank();
    std::size_t row = 1;
    std::ptrdiff_t da = 1, db = 1;
    while (outer) {
        const auto k = outer - 1;
        const auto n = a.shape()[k];
        if (n > 1) {
            if (row == 1) {
                da = a.strides()[k];
                db = b.strides()[k];
            } else if (std::size_t(a.strides()[k]) != row * da ||
                       std::size_t(b.strides()[k]) != row * db) {
                break;
            }
            row *= n;
        }
        --outer;
    }
    auto x = a.origin(), y = b.origin();
    // A pitched plane advances by two fixed strides. Only multiple outer
    // axes need per-axis counters to carry between rows.
    Shape index(outer > 1 ? outer : 0, 0);
    for (std::size_t i = 0; i < a.size(); i += row) {
        for (std::size_t j = 0; j < row;) {
            checkpoint(stop);
            const auto count = std::min<std::size_t>(row - j, 16384);
            // Modular arithmetic applies signed steps to unsigned offsets.
            // View validation proves that every visited offset is in range.
            sink({i + j, count, x + j * da, y + j * db, da, db});
            j += count;
        }
        if (outer == 1) {
            x += a.strides().front();
            y += b.strides().front();
            continue;
        }
        for (auto k = index.size(); k--;) {
            if (++index[k] < a.shape()[k]) {
                x += a.strides()[k];
                y += b.strides()[k];
                break;
            }
            index[k] = 0;
            x -= (a.shape()[k] - 1) * a.strides()[k];
            y -= (b.shape()[k] - 1) * b.strides()[k];
        }
    }
    checkpoint(stop);
}

} // namespace

void blocks(const View &a, const View &b, const BlockSink &sink, const std::stop_token &stop) {
    walk(a.layout(), b.layout(), sink, stop);
}

void blocks(const View &a, const Writable &b, const BlockSink &sink, const std::stop_token &stop) {
    check_output(a, b);
    walk(a.layout(), b.layout(), sink, stop);
}

} // namespace didpix::tensor
