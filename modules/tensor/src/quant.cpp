#include <didpix/tensor/encode.hpp>
#include <didpix/tensor/cast.hpp>
#include <didpix/buf/access.hpp>
#include <cmath>
#include <limits>
#include <utility>

#if defined(__SSE2__) || defined(_M_X64)
#include <emmintrin.h>
#endif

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

#if defined(__SSE2__) || defined(_M_X64)
// Float inputs are exactly representable in binary64. Clamp the quotient
// before integer conversion so infinities saturate and the rounded value
// always fits int32. Add the zero point only after ties-to-even rounding.
template <class Q>
std::size_t encode_bytes(const std::byte *src, std::byte *dst, std::size_t n, double scale,
                         std::int64_t zero) {
    if (_MM_GET_ROUNDING_MODE() != _MM_ROUND_NEAREST) {
        return 0;
    }
    const auto divisor = _mm_set1_pd(scale);
    const auto low = _mm_set1_pd(std::numeric_limits<Q>::lowest() - zero);
    const auto high = _mm_set1_pd(std::numeric_limits<Q>::max() - zero);
    const auto offset = _mm_set1_epi32(static_cast<int>(zero));
    const auto round_pair = [&](const __m128 values) {
        const auto x = _mm_div_pd(_mm_cvtps_pd(values), divisor);
        return _mm_cvtpd_epi32(_mm_min_pd(high, _mm_max_pd(low, x)));
    };
    std::size_t i = 0;
    for (; i + 4 <= n; i += 4) {
        __m128 x;
        std::memcpy(&x, src + i * sizeof(float), sizeof(x));
        if (_mm_movemask_ps(_mm_cmpunord_ps(x, x))) {
            throw std::range_error("Cannot quantize NaN");
        }
        const auto codes = _mm_unpacklo_epi64(round_pair(x), round_pair(_mm_movehl_ps(x, x)));
        const auto values = _mm_add_epi32(codes, offset);
        const auto words = _mm_packs_epi32(values, values);
        const auto packed =
            std::is_signed_v<Q> ? _mm_packs_epi16(words, words) : _mm_packus_epi16(words, words);
        std::memcpy(dst + i, &packed, 4);
    }
    return i;
}

// Extend eight bytes before subtracting the zero point. Every difference
// fits in a signed word and converts exactly to binary64. Narrow only
// after multiplication, including when the scale is not a float32 value.
template <class Q>
std::size_t decode_contiguous(const std::byte *src, std::byte *dst, std::size_t n, double scale,
                              int zero) {
    const auto factor = _mm_set1_pd(scale);
    const auto offset = _mm_set1_epi16(static_cast<short>(zero));
    const auto four = [&](const __m128i codes) {
        const auto lo = _mm_cvtepi32_pd(codes);
        const auto hi = _mm_cvtepi32_pd(_mm_srli_si128(codes, 8));
        return _mm_movelh_ps(_mm_cvtpd_ps(_mm_mul_pd(lo, factor)),
                             _mm_cvtpd_ps(_mm_mul_pd(hi, factor)));
    };
    std::size_t i = 0;
    for (; i + 8 <= n; i += 8) {
        __m128i bytes{};
        std::memcpy(&bytes, src + i, 8);
        const auto sign =
            std::is_signed_v<Q> ? _mm_cmpgt_epi8(_mm_setzero_si128(), bytes) : _mm_setzero_si128();
        const auto words = _mm_sub_epi16(_mm_unpacklo_epi8(bytes, sign), offset);
        const auto high = _mm_srai_epi16(words, 15);
        const auto a = four(_mm_unpacklo_epi16(words, high));
        const auto b = four(_mm_unpackhi_epi16(words, high));
        std::memcpy(dst + i * sizeof(float), &a, sizeof(a));
        std::memcpy(dst + (i + 4) * sizeof(float), &b, sizeof(b));
    }
    return i;
}
#endif

// A single scale has no channel state. Hoist both coefficients out of
// the traversal and preserve the specified double division before rounding.
template <class R, class Q>
void encode_shared(const View &src, const Writable &dst, double scale, std::int64_t zero,
                   const std::stop_token &stop) {
    blocks(
        src, dst,
        [&](Block v) {
            std::size_t i = 0;
#if defined(__SSE2__) || defined(_M_X64)
            if constexpr (std::is_same_v<R, float> && sizeof(Q) == 1) {
                if (v.da == 1 && v.db == 1) {
                    i = encode_bytes<Q>(src.storage().data() + v.a * sizeof(float),
                                        dst.storage().data() + v.b, v.count, scale, zero);
                }
            }
#endif
            for (; i < v.count; ++i) {
                const auto x = load<R>(src.storage().data() + (v.a + i * v.da) * sizeof(R));
                const auto code = detail::encode<Q>(x / scale, zero);
                std::memcpy(dst.storage().data() + (v.b + i * v.db) * sizeof(Q), &code, sizeof(Q));
            }
        },
        stop);
}

// A byte minus its validated zero point is in [-255, 255]. An int
// suffices for the subtraction. Keep the product in binary64.
template <class Q>
void decode_bytes(const View &src, const Writable &dst, double scale, int zero,
                  const std::stop_token &stop) {
    blocks(
        src, dst,
        [&](Block v) {
            std::size_t i = 0;
#if defined(__SSE2__) || defined(_M_X64)
            if (v.da == 1 && v.db == 1) {
                i = decode_contiguous<Q>(src.storage().data() + v.a,
                                         dst.storage().data() + v.b * sizeof(float), v.count, scale,
                                         zero);
            }
#endif
            for (; i < v.count; ++i) {
                const int code = load<Q>(src.storage().data() + (v.a + i * v.da));
                const float value = static_cast<float>((code - zero) * scale);
                std::memcpy(dst.storage().data() + (v.b + i * v.db) * sizeof(float), &value,
                            sizeof(value));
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
    } else if constexpr (std::is_same_v<R, float> && sizeof(Q) == 1) {
        if (!p.axis) {
            return decode_bytes<Q>(src, dst, p.scales.front(),
                                   p.zeros.empty() ? 0 : static_cast<int>(p.zeros.front()), stop);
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
