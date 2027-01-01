#include <didpix/tensor/cast.hpp>
#include <didpix/tensor/copy.hpp>
#include <bit>
#include <cmath>
#include <limits>
#include <utility>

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
