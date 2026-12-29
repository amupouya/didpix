#include <didpix/tensor/cast.hpp>
#include <bit>
#include <cmath>
#include <limits>

namespace didpix::tensor {

static_assert(sizeof(float) == 4 && sizeof(double) == 8 && std::numeric_limits<float>::is_iec559 &&
              std::numeric_limits<double>::is_iec559);

float decode(BF16 v) {
    return std::bit_cast<float>(std::uint32_t{v.bits} << 16);
}

float decode(F16 v) {
    const auto sign = static_cast<std::uint32_t>(v.bits & 0x8000) << 16;
    const unsigned exp = (v.bits >> 10) & 31, frac = v.bits & 1023;
    if (!exp && frac) {
        return std::ldexp(static_cast<float>(sign ? -int(frac) : int(frac)), -24);
    }
    const auto biased = exp == 31 ? 255u : exp ? exp + 112 : 0;
    return std::bit_cast<float>(sign | (biased << 23) | (frac << 13));
}

namespace {

// Use the binary64 significand directly to avoid double rounding through
// binary32. The same rounding step handles carry into the next exponent
// and the transition between subnormal and normal representations.
template <int Fraction, int Bias>
std::uint16_t narrow(double value) {
    constexpr unsigned inf = (Bias * 2 + 1) << Fraction;
    const auto bits = std::bit_cast<std::uint64_t>(value);
    const auto sign = static_cast<unsigned>((bits >> 48) & 0x8000);
    const auto exponent = static_cast<int>((bits >> 52) & 2047);
    const auto fraction = bits & ((std::uint64_t{1} << 52) - 1);
    if (exponent == 2047) {
        return sign | inf | (fraction ? (1u << (Fraction - 1)) : 0u);
    }
    const auto target = exponent - 1023 + Bias;
    if (target > 2 * Bias) {
        return sign | inf;
    }
    if (target < -Fraction) {
        return sign;
    }
    const auto shift = 52 - Fraction + (target > 0 ? 0 : 1 - target);
    const auto significand = fraction | (std::uint64_t{1} << 52);
    const auto half_way = std::uint64_t{1} << (shift - 1);
    const auto kept = significand >> shift;
    const auto rounded = (significand + half_way - 1 + (kept & 1)) >> shift;
    const auto base = target > 0 ? (target - 1) << Fraction : 0;
    return static_cast<std::uint16_t>(sign | (base + rounded));
}

} // namespace

F16 half(double value) {
    return {narrow<10, 15>(value)};
}

BF16 bfloat(double value) {
    return {narrow<7, 127>(value)};
}

} // namespace didpix::tensor
