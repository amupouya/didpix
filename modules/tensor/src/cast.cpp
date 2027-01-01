#include <didpix/tensor/cast.hpp>
#include <didpix/tensor/copy.hpp>
#include <bit>
#include <cmath>
#include <limits>
#include <utility>

#if defined(__SSE2__) || defined(_M_X64)
#include <emmintrin.h>
#endif

namespace didpix::tensor {

namespace {

// A direct int64 -> double conversion can turn a near tie into an exact
// bfloat16 midpoint. Preserve discarded low bits in an odd significand
// before the final nearest-even rounding.
template <class T>
double intermediate(T value) {
    if constexpr (std::is_integral_v<T> && sizeof(T) == 8) {
        const auto bits = static_cast<std::uint64_t>(value);
        const bool negative = std::cmp_less(value, 0);
        const auto magnitude = negative ? 0 - bits : bits;
        const int shift =
            static_cast<int>(std::bit_width(magnitude)) - std::numeric_limits<double>::digits;
        if (shift > 0) {
            auto top = magnitude >> shift;
            if ((top << shift) != magnitude) {
                top |= 1;
            }
            const auto v = std::ldexp(static_cast<double>(top), shift);
            return negative ? -v : v;
        }
    }
    return static_cast<double>(value);
}

template <class T, class U>
T to_integer(U value, Overflow policy) {
    using Limits = std::numeric_limits<T>;
    bool below, above;
    if constexpr (std::is_integral_v<U>) {
        below = std::cmp_less(value, Limits::lowest());
        above = std::cmp_greater(value, Limits::max());
    } else {
        if (std::isnan(value)) {
            throw std::range_error("NaN to integer");
        }
        // Compare against a power of two, since INT64_MAX and UINT64_MAX
        // are not representable in binary64.
        const auto upper = std::ldexp(U{1}, Limits::digits);
        value = std::trunc(value);
        below = value < (std::is_signed_v<T> ? -upper : U{0});
        above = value >= upper;
    }
    if (!below && !above) {
        return static_cast<T>(value);
    }
    if (policy == Overflow::reject) {
        throw std::range_error("Integer cast out of range");
    }
    return below ? Limits::lowest() : Limits::max();
}

template <class U>
Boolean to_boolean(U value) {
    if constexpr (std::is_floating_point_v<U>) {
        if (std::isnan(value)) {
            throw std::range_error("NaN to bool");
        }
    }
    return {static_cast<std::uint8_t>(value != 0)};
}

// A normal binary32 value that remains normal in binary16 loses exactly
// 13 fraction bits. Adding half an ulp minus one plus the retained low
// bit implements ties-to-even, including carry into the next exponent.
// The shared converter handles subnormals, infinities and NaNs.
F16 from_float(float value) {
    const auto bits = std::bit_cast<std::uint32_t>(value);
    const auto sign = (bits >> 16) & 0x8000u;
    const auto magnitude = bits & 0x7fffffffu;
    if (magnitude == 0) {
        return {static_cast<std::uint16_t>(sign)};
    }
    if (magnitude < 0x38800000u || magnitude >= 0x47800000u) {
        return half(value);
    }
    const auto rounded = magnitude + 0xfffu + ((magnitude >> 13) & 1u);
    return {static_cast<std::uint16_t>(sign | ((rounded - 0x38000000u) >> 13))};
}

template <class T, class U>
T convert(U value, Overflow policy) {
    if constexpr (std::is_same_v<T, F16> && std::is_same_v<U, float>) {
        return from_float(value);
    } else if constexpr (std::is_same_v<T, F16>) {
        return half(static_cast<double>(value));
    } else if constexpr (std::is_same_v<T, BF16>) {
        return bfloat(intermediate(value));
    } else if constexpr (std::is_same_v<T, Boolean>) {
        return to_boolean(value);
    } else if constexpr (std::is_floating_point_v<T>) {
        return static_cast<T>(value);
    } else {
        return to_integer<T>(value, policy);
    }
}

#if defined(__SSE2__) || defined(_M_X64)
// A byte expands to four bytes. For large destinations avoid fetching the
// old cache lines just to overwrite them. Only stream complete aligned
// lines. Edges use regular byte stores, including at cancellation boundaries.
void stream_pixels(const std::byte *src, std::byte *dst, std::size_t count) {
    const auto scalar = [&] {
        const float value = std::to_integer<unsigned char>(*src++);
        std::memcpy(dst, &value, sizeof(value));
        dst += sizeof(value);
        --count;
    };
    while (count && reinterpret_cast<std::uintptr_t>(dst) % 64) {
        scalar();
    }
    const auto zero = _mm_setzero_si128();
    auto store = [](std::byte *p, __m128i ints) {
        const auto floats = _mm_cvtepi32_ps(ints);
        _mm_stream_si128(reinterpret_cast<__m128i *>(p), _mm_castps_si128(floats));
    };
    while (count >= 16) {
        __m128i bytes;
        std::memcpy(&bytes, src, sizeof(bytes));
        const auto lo = _mm_unpacklo_epi8(bytes, zero);
        const auto hi = _mm_unpackhi_epi8(bytes, zero);
        store(dst, _mm_unpacklo_epi16(lo, zero));
        store(dst + 16, _mm_unpackhi_epi16(lo, zero));
        store(dst + 32, _mm_unpacklo_epi16(hi, zero));
        store(dst + 48, _mm_unpackhi_epi16(hi, zero));
        src += 16;
        dst += 64;
        count -= 16;
    }
    _mm_sfence();
    while (count) {
        scalar();
    }
}
#endif

// Unit steps let the compiler widen multiple pixels at once. Keep byte
// loads and stores because tensor storage can be unaligned. Wide and
// negative steps use the same conversion with the validated offsets.
template <class S, class D>
void convert_block(const std::byte *src, std::byte *dst, Block v, Overflow policy) {
    auto apply = [&](std::size_t da, std::size_t db) {
        for (std::size_t j = 0; j < v.count; ++j) {
            const auto value = load<S>(src + (v.a + j * da) * sizeof(S));
            const auto out = convert<D>(value, policy);
            std::memcpy(dst + (v.b + j * db) * sizeof(D), &out, sizeof(D));
        }
    };
    if constexpr (std::is_integral_v<S> && std::is_floating_point_v<D>) {
        if (v.da == 1 && v.db == 1) {
            return apply(1, 1);
        }
    }
    apply(v.da, v.db);
}

} // namespace

void cast(const View &source, const Writable &dest, Overflow policy, const std::stop_token &stop) {
    if (policy != Overflow::reject && policy != Overflow::saturate) {
        throw std::invalid_argument("Unknown cast policy");
    }
    if (source.dtype() == dest.dtype()) {
        return copy(source, dest, stop);
    }
#if defined(__SSE2__) || defined(_M_X64)
    // Select the write policy once for the entire cast. Small images keep
    // the ordinary cached conversion, with no extra per-block checks.
    constexpr std::size_t stream_threshold = 4 * 1024 * 1024;
    if (source.dtype() == DType::u8 && dest.dtype() == DType::f32 &&
        source.layout().size() >= stream_threshold &&
        reinterpret_cast<std::uintptr_t>(dest.storage().data()) % sizeof(float) == 0) {
        const auto *src = source.storage().data();
        auto *dst = dest.storage().data();
        return blocks(
            source, dest,
            [src, dst](Block v) {
                if (v.da == 1 && v.db == 1 && v.count >= 1024) {
                    return stream_pixels(src + v.a, dst + v.b * sizeof(float), v.count);
                }
                convert_block<std::uint8_t, float>(src, dst, v, Overflow::reject);
            },
            stop);
    }
#endif
    visit(source.dtype(), [&]<class S> {
        visit(dest.dtype(), [&]<class D> {
            auto block = [&](Block v) {
                convert_block<S, D>(source.storage().data(), dest.storage().data(), v, policy);
            };
            blocks(source, dest, block, stop);
        });
    });
}

} // namespace didpix::tensor
