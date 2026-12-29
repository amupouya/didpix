#pragma once

#include <math/wide_integer/uintwide_t.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>

namespace didpix::geo::pred_detail {

// Every nonzero binary64 coordinate is a signed 53-bit integer times
// a power of two. Align exponents before evaluating a doubtful determinant.
// Even the full exponent spread needs at most 3 * (2097 + 54) + 3 bits.
template <unsigned Bits, std::size_t N, class Eval>
long double exact(const std::array<double, N> &values, int base, Eval evaluate) {
    using Int = math::wide_integer::uintwide_t<Bits, std::uint32_t, void, true>;
    std::array<Int, N> scaled{};
    for (std::size_t i = 0; i < N; ++i) {
        if (values[i] == 0) {
            scaled[i] = 0;
            continue;
        }
        int e;
        const double f = std::frexp(values[i], &e);
        scaled[i] = Int{static_cast<std::int64_t>(std::ldexp(f, 53))} << (e - base);
    }
    const auto det = evaluate(scaled);
    if constexpr (N == 12) {
        return (det > 0) - (det < 0);
    }
    if (det == 0) {
        return 0;
    }
    // Keep the sign exact. Retain the leading bits for intersection parameters.
    const Int magnitude = det < 0 ? -det : det;
    const int shift = std::max(0, static_cast<int>(msb(magnitude)) - 62);
    const auto leading = static_cast<std::uint64_t>(magnitude >> shift);
    const auto value = std::ldexp(static_cast<long double>(leading), shift + 2 * (base - 53));
    const auto positive = std::max(value, std::numeric_limits<long double>::denorm_min());
    return det < 0 ? -positive : positive;
}

template <int Degree, std::size_t N, class Eval>
long double determinant(const std::array<double, N> &v, Eval evaluate) {
    static_assert(std::numeric_limits<double>::is_iec559 &&
                  std::numeric_limits<double>::digits == 53);
    double scale = 0;
    for (double value : v) {
        scale = std::max(scale, std::abs(value));
    }
    if (scale == 0) {
        return 0;
    }
    // A conservative roundoff bound for at most six signed products of
    // differences bounded by 2*scale. Only well-separated signs take this path.
    if (scale >= 0x1p-200 && scale <= 0x1p200) {
        const double det = evaluate(v);
        const double bound = 1024 * std::numeric_limits<double>::epsilon() * scale * scale *
                             (Degree == 3 ? scale : 1);
        if (std::abs(det) > bound) {
            return det;
        }
    }
    int low = 1024, high = -1074;
    for (double value : v) {
        if (value == 0) {
            continue;
        }
        int e;
        std::frexp(value, &e);
        low = std::min(low, e);
        high = std::max(high, e);
    }
    if (high - low <= 28) {
        return exact<256>(v, low, evaluate);
    }
    return exact<8192>(v, low, evaluate);
}

} // namespace didpix::geo::pred_detail
