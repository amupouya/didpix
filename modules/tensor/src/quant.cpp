#include <didpix/tensor/encode.hpp>
#include <didpix/tensor/cast.hpp>
#include <didpix/buf/access.hpp>
#include <cmath>
#include <limits>
#include <utility>

namespace didpix::tensor {

namespace {

template <class Q>
std::size_t validate(Quant p, const Writable &dest) {
    buf::disjoint(p.scales, dest.footprint());
    buf::disjoint(p.zeros, dest.footprint());
    const auto &layout = dest.layout();
    const auto dim = p.axis ? axis(*p.axis, layout.rank()) : 0;
    const auto n = p.axis ? layout.shape()[dim] : 1;
    if (p.scales.size() != n || (!p.zeros.empty() && p.zeros.size() != n)) {
        throw std::invalid_argument("Quantization parameter count mismatch");
    }
    for (double scale : p.scales) {
        if (!std::isfinite(scale) || scale <= 0) {
            throw std::invalid_argument("Invalid quantization scale");
        }
    }
    for (auto zero : p.zeros) {
        if (!std::in_range<Q>(zero)) {
            throw std::invalid_argument("Zero point outside integer range");
        }
    }
    if (!p.axis || !layout.size()) {
        return layout.size();
    }
    std::size_t inner = 1;
    for (auto i = dim + 1; i < layout.rank(); ++i) {
        inner *= layout.shape()[i];
    }
    return inner;
}

template <class R>
R real(double value) {
    if constexpr (std::is_same_v<R, F16>) {
        return half(value);
    } else if constexpr (std::is_same_v<R, BF16>) {
        return bfloat(value);
    } else {
        return static_cast<R>(value);
    }
}

// A single scale has no channel state. Hoist both coefficients out of
// the traversal and preserve the specified double division before rounding.
template <class R, class Q>
void encode_shared(const View &src, const Writable &dst, double scale, std::int64_t zero,
                   const std::stop_token &stop) {
    blocks(
        src, dst,
        [&](Block v) {
            for (std::size_t i = 0; i < v.count; ++i) {
                const auto x = load<R>(src.storage().data() + (v.a + i * v.da) * sizeof(R));
                const auto code = detail::encode<Q>(x / scale, zero);
                std::memcpy(dst.storage().data() + (v.b + i * v.db) * sizeof(Q), &code, sizeof(Q));
            }
        },
        stop);
}

template <bool encode_values, class R, class Q>
void run(const View &src, const Writable &dst, Quant p, const std::stop_token &stop) {
    const auto inner = validate<Q>(p, dst);
    if constexpr (encode_values) {
        if (!p.axis) {
            return encode_shared<R, Q>(src, dst, p.scales.front(),
                                       p.zeros.empty() ? 0 : p.zeros.front(), stop);
        }
    }
    using S = std::conditional_t<encode_values, R, Q>;
    using D = std::conditional_t<encode_values, Q, R>;
    blocks(
        src, dst,
        [&](Block v) {
            // Derive the logical channel at a block boundary, then advance
            // counters. Physical strides may use a different axis order.
            auto k = (v.first / inner) % p.scales.size();
            auto remaining = inner - v.first % inner;
            for (std::size_t i = 0; i < v.count; ++i) {
                const auto x = load<S>(src.storage().data() + (v.a + i * v.da) * sizeof(S));
                const auto zero = p.zeros.empty() ? 0 : p.zeros[k];
                D result;
                if constexpr (encode_values) {
                    result = detail::encode<Q>(x / p.scales[k], zero);
                } else {
                    result = real<R>((static_cast<std::int64_t>(x) - zero) * p.scales[k]);
                }
                std::memcpy(dst.storage().data() + (v.b + i * v.db) * sizeof(D), &result,
                            sizeof(D));
                if (!--remaining) {
                    remaining = inner;
                    if (++k == p.scales.size()) {
                        k = 0;
                    }
                }
            }
        },
        stop);
}

template <bool encode_values>
void apply(const View &src, const Writable &dst, Quant p, const std::stop_token &stop) {
    checkpoint(stop);
    visit(encode_values ? src.dtype() : dst.dtype(), [&]<class R> {
        if constexpr (std::is_floating_point_v<R> || std::is_same_v<R, F16> ||
                      std::is_same_v<R, BF16>) {
            visit(encode_values ? dst.dtype() : src.dtype(), [&]<class Q> {
                if constexpr (std::is_integral_v<Q> && sizeof(Q) <= 4) {
                    run<encode_values, R, Q>(src, dst, p, stop);
                } else {
                    throw std::invalid_argument("Expected an 8/16/32 bit integer tensor");
                }
            });
        } else {
            throw std::invalid_argument("Expected a real tensor");
        }
    });
}

} // namespace

template <class Q>
Quantizer<Q>::Quantizer(const Writable &dest, Quant params) : params_(params) {
    visit(dest.dtype(), []<class T> {
        if constexpr (!std::is_same_v<T, Q>) {
            throw std::invalid_argument("Wrong quantizer storage type");
        }
    });
    validate<Q>(params, dest);
}

template class Quantizer<std::uint8_t>;
template class Quantizer<std::int8_t>;
template class Quantizer<std::uint16_t>;
template class Quantizer<std::int16_t>;
template class Quantizer<std::uint32_t>;
template class Quantizer<std::int32_t>;

void quantize(const View &src, const Writable &dst, Quant p, const std::stop_token &stop) {
    apply<true>(src, dst, p, stop);
}

void dequantize(const View &src, const Writable &dst, Quant p, const std::stop_token &stop) {
    apply<false>(src, dst, p, stop);
}

} // namespace didpix::tensor
