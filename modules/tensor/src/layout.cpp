#include <didpix/tensor/size.hpp>
#include <didpix/buf/size.hpp>
#include <algorithm>
#include <utility>

namespace didpix::tensor {

namespace {

void check_rank(std::size_t n) {
    if (n > max_rank) {
        throw std::length_error("Tensor rank exceeds 64");
    }
}

void check_order(Order order) {
    if (order != Order::row && order != Order::column) {
        throw std::invalid_argument("Unknown tensor order");
    }
}

} // namespace

std::size_t width(DType type) {
    using enum DType;
    switch (type) {
    case boolean:
    case u8:
    case i8:
        return 1;
    case u16:
    case i16:
    case f16:
    case bf16:
        return 2;
    case i32:
    case u32:
    case f32:
        return 4;
    case i64:
    case u64:
    case f64:
        return 8;
    }
    throw std::invalid_argument("Unknown tensor dtype");
}

std::size_t axis(std::ptrdiff_t index, std::size_t rank) {
    check_rank(rank);
    if (index < 0) {
        index += static_cast<std::ptrdiff_t>(rank);
    }
    if (index < 0 || static_cast<std::size_t>(index) >= rank) {
        throw std::out_of_range("Axis outside rank");
    }
    return static_cast<std::size_t>(index);
}

bool matches(std::span<const std::size_t> shape, std::span<const std::int64_t> signature) {
    check_rank(shape.size());
    check_rank(signature.size());
    if (std::ranges::any_of(signature, [](auto d) { return d < -1; })) {
        throw std::invalid_argument("Invalid signature dimension");
    }
    return std::equal(shape.begin(), shape.end(), signature.begin(), signature.end(),
                      [](auto n, auto d) { return d == -1 || std::cmp_equal(n, d); });
}

Shape infer(std::span<const std::int64_t> dims, std::size_t count) {
    check_rank(dims.size());
    Shape result;
    result.reserve(dims.size());
    auto missing = dims.size();
    for (auto d : dims) {
        if (d == -1 && missing == dims.size()) {
            missing = result.size();
            result.push_back(1);
        } else {
            if (d < 0) {
                throw std::invalid_argument("Invalid inferred dimension");
            }
            if (!std::in_range<std::size_t>(d)) {
                throw std::overflow_error("Dimension too large");
            }
            result.push_back(static_cast<std::size_t>(d));
        }
    }
    const auto product = buf::elements(result);
    if (missing != dims.size()) {
        if (!product || count % product) {
            throw std::invalid_argument("Ambiguous or inexact inferred shape");
        }
        result[missing] = count / product;
    } else if (product != count) {
        throw std::invalid_argument("Element count mismatch");
    }
    return result;
}

CompactSize compact_size(std::span<const std::size_t> shape, Order order) {
    check_rank(shape.size());
    check_order(order);
    const auto count = buf::elements(shape);
    // Compact pitches grow monotonically. Only the outermost pitch can
    // determine whether the complete layout fits signed storage offsets.
    if (!std::in_range<std::ptrdiff_t>(count)) {
        const auto outer = order == Order::row ? shape.front() : shape.back();
        if (!std::in_range<std::ptrdiff_t>(count / outer)) {
            throw std::overflow_error("Stride too large");
        }
    }
    return {count};
}

std::size_t CompactSize::bytes(DType type) const {
    return buf::mul(elements, width(type));
}

Layout::Layout(Shape shape, Order order) : shape_(std::move(shape)) {
    size_ = compact_size(shape_, order).elements;
    strides_.resize(rank());
    if (!size_) {
        return;
    }
    std::size_t pitch = 1;
    for (std::size_t k = 0; k < rank(); ++k) {
        const auto i = order == Order::row ? rank() - 1 - k : k;
        strides_[i] = static_cast<std::ptrdiff_t>(pitch);
        pitch *= shape_[i];
    }
}

Layout::Layout(Shape shape, Strides strides, std::size_t origin)
    : shape_(std::move(shape)), strides_(std::move(strides)), origin_(origin) {
    check_rank(rank());
    if (rank() != strides_.size()) {
        throw std::invalid_argument("Shape and stride ranks differ");
    }
    size_ = buf::elements(shape_);
}

std::size_t Layout::bytes(DType t) const {
    return CompactSize{size_}.bytes(t);
}

bool Layout::compact(Order order) const {
    check_order(order);
    if (!size_) {
        return true;
    }
    std::size_t pitch = 1;
    for (std::size_t k = 0; k < rank(); ++k) {
        const auto i = order == Order::row ? rank() - 1 - k : k;

        // A singleton axis never changes the address, so its stride cannot break contiguity.
        if (shape_[i] > 1 && !std::cmp_equal(strides_[i], pitch)) {
            return false;
        }
        pitch *= shape_[i];
    }
    return true;
}

std::size_t Layout::offset(std::span<const std::size_t> coords) const {
    if (coords.size() != rank()) {
        throw std::invalid_argument("Index rank mismatch");
    }
    auto result = origin_;
    for (std::size_t i = 0; i < rank(); ++i) {
        if (coords[i] >= shape_[i]) {
            throw std::out_of_range("Tensor index outside shape");
        }
        const auto step = strides_[i];
        if (step < 0) {
            const auto back = buf::mul(coords[i], std::size_t{0} - static_cast<std::size_t>(step));
            if (back > result) {
                throw std::out_of_range("Negative storage index");
            }
            result -= back;
        } else {
            result = buf::add(result, buf::mul(coords[i], step));
        }
    }
    return result;
}

} // namespace didpix::tensor
