#include <didpix/tensor/copy.hpp>
#include <cstring>
#include <functional>
#include <stdexcept>

namespace didpix::tensor {

namespace {

template <std::size_t N>
void scatter(const std::byte *src, std::byte *dst, Block row) {
    for (std::size_t i = 0; i < row.count; ++i) {
        std::memcpy(dst + (row.b + i * row.db) * N, src + (row.a + i * row.da) * N, N);
    }
}

} // namespace

void copy(const View &source, const Writable &dest, const std::stop_token &stop) {
    if (source.dtype() != dest.dtype()) {
        throw std::invalid_argument("Copy requires equal dtypes");
    }
    // Let libc choose a bulk transfer strategy when no cancellation can
    // arrive. A live stop token keeps the bounded checks in blocks().
    if (!stop.stop_possible() && source.layout().compact() && dest.layout().compact()) {
        check_output(source, dest);
        const auto bytes = source.footprint().size();
        if (bytes) {
            std::memcpy(dest.storage().data() + dest.layout().origin() * width(dest.dtype()),
                        source.footprint().data(), bytes);
        }
        return;
    }
    const auto item = width(source.dtype());
    const auto *src = source.storage().data();
    auto *dst = dest.storage().data();
    const auto transfer = [&](Block row) {
        if (row.da == 1 && row.db == 1) {
            // A contiguous pair of spans can be copied byte for byte without interpreting
            // floating-point payloads.
            std::memcpy(dst + item * row.b, src + item * row.a, item * row.count);
            return;
        }
        switch (item) {
        case 1:
            return scatter<1>(src, dst, row);
        case 2:
            return scatter<2>(src, dst, row);
        case 4:
            return scatter<4>(src, dst, row);
        case 8:
            return scatter<8>(src, dst, row);
        default:
            throw std::logic_error("Unsupported element width");
        }
    };
    // blocks consumes the callback synchronously. Borrow the closure so
    // std::function does not need to allocate storage for its captures.
    blocks(source, dest, std::cref(transfer), stop);
}

Tensor pack(const View &source, std::size_t max_bytes, Order order, const std::stop_token &stop) {
    checkpoint(stop);
    Tensor result(source.dtype(), source.layout().shape(), max_bytes, order);
    copy(source, result.write(), stop);
    return result;
}

} // namespace didpix::tensor
