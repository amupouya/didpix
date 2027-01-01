#include <didpix/tensor/compare.hpp>
#include <didpix/tensor/cast.hpp>
#include <algorithm>
#include <cmath>
#include <cstring>

namespace didpix::tensor {

namespace {

// A block contains at most 16384 bytes. Its sum of squares fits uint32,
// and n*sum(x²) and sum(x)² both fit 44 bits. Subtract as integers before
// converting to avoid losing the variance of nearly constant images.
void merge_bytes(const View &source, Block block, Stats &out, long double &mean, long double &m2) {
    std::uint32_t sum = 0, squares = 0;
    std::uint8_t low = 255, high = 0;
    const auto collect = [&](std::ptrdiff_t step) {
        for (std::size_t i = 0; i < block.count; ++i) {
            const auto value = std::to_integer<std::uint8_t>(source.storage()[block.a + i * step]);
            sum += value;
            squares += value * value;
            low = std::min(low, value);
            high = std::max(high, value);
        }
    };
    if (block.da == 1) {
        collect(1);
    } else {
        collect(block.da);
    }
    out.minimum = std::min<long double>(out.minimum.value_or(low), low);
    out.maximum = std::max<long double>(out.maximum.value_or(high), high);
    const auto n = static_cast<std::uint64_t>(block.count);
    const auto centered = n * squares - std::uint64_t{sum} * sum;
    const auto delta = static_cast<long double>(sum) / n - mean;
    const auto weight = static_cast<long double>(n) / (out.finite + n);
    m2 += static_cast<long double>(centered) / n + delta * delta * out.finite * weight;
    mean += delta * weight;
    out.finite += block.count;
}

} // namespace

Stats stats(const View &source, const std::stop_token &stop) {
    Stats out;
    long double mean = 0, m2 = 0;
    visit(source.dtype(), [&]<class T> {
        blocks(
            source, source,
            [&](Block v) {
                if constexpr (std::is_same_v<T, std::uint8_t>) {
                    return merge_bytes(source, v, out, mean, m2);
                }
                for (std::size_t i = 0; i < v.count; ++i) {
                    const long double x =
                        load<T>(source.storage().data() + (v.a + i * v.da) * sizeof(T));
                    if (std::isnan(x)) {
                        ++out.nan;
                        continue;
                    }
                    if (std::isinf(x)) {
                        if (x > 0) {
                            ++out.positive_inf;
                        } else {
                            ++out.negative_inf;
                        }
                        continue;
                    }
                    if (!out.finite || x < *out.minimum) {
                        out.minimum = x;
                    }
                    if (!out.finite || x > *out.maximum) {
                        out.maximum = x;
                    }
                    // Welford's update avoids subtracting two large raw moments.
                    const auto delta = x - mean;
                    mean += delta / ++out.finite;
                    m2 += delta * (x - mean);
                }
            },
            stop);
    });
    if (out.finite) {
        out.mean = mean;
        out.stddev = std::sqrt(m2 / out.finite);
        if (!std::isfinite(mean) || !std::isfinite(*out.stddev)) {
            throw std::range_error("Tensor statistics overflow");
        }
    }
    return out;
}

namespace {

template <class T>
std::uint64_t magnitude(T value) {
    const auto bits = static_cast<std::uint64_t>(value);
    if constexpr (std::is_signed_v<T>) {
        if (value < 0) {
            return 0 - bits;
        }
    }
    return bits;
}

template <class A, class B>
long double distance(A a, B b) {
    // Subtract integral magnitudes before any precision-losing conversion.
    if constexpr (std::is_integral_v<A> && std::is_integral_v<B>) {
        const auto x = magnitude(a), y = magnitude(b);
        if ((a < 0) != (b < 0)) {
            return static_cast<long double>(x) + y;
        }
        return x < y ? y - x : x - y;
    } else if constexpr (std::is_integral_v<A> && sizeof(A) == 8) {
        const auto x = magnitude(a);
        const auto y = std::abs(static_cast<long double>(b));
        if ((a < 0) != (b < 0)) {
            return x + y;
        }
        if (y >= 0x1p64L) {
            return (y - 0x1p64L) + 1 + (UINT64_MAX - x);
        }
        const auto whole = static_cast<std::uint64_t>(y);
        const auto fraction = y - whole;
        return whole >= x ? (whole - x) + fraction : (x - whole) - fraction;
    } else if constexpr (std::is_integral_v<B> && sizeof(B) == 8) {
        return distance(b, a);
    } else {
        return std::abs(static_cast<long double>(a) - static_cast<long double>(b));
    }
}

// Each distance is an integer in [0, 255]. Accumulating before division
// makes the mean independent of where the first mismatch occurs.
Difference compare_bytes(const View &actual, const View &reference, Tolerance t,
                         const std::stop_token &stop) {
    Difference out;
    out.count = out.finite_pairs = actual.layout().size();
    std::uint64_t sum = 0;
    int maximum = 0;
    blocks(
        actual, reference,
        [&](Block v) {
            const auto *a = actual.storage().data() + v.a;
            const auto *b = reference.storage().data() + v.b;
            if (v.da == 1 && v.db == 1 && std::memcmp(a, b, v.count) == 0) {
                return;
            }
            for (std::size_t i = 0; i < v.count; ++i) {
                const auto x = std::to_integer<int>(actual.storage()[v.a + i * v.da]);
                const auto y = std::to_integer<int>(reference.storage()[v.b + i * v.db]);
                const int diff = std::abs(x - y);
                sum += diff;
                maximum = std::max(maximum, diff);
                if (diff && (t.relative == 0
                                 ? diff > t.absolute
                                 : diff > t.absolute + t.relative * static_cast<long double>(y))) {
                    if (!out.first) {
                        out.first = v.first + i;
                    }
                    ++out.mismatches;
                }
            }
        },
        stop);
    out.max_abs = maximum;
    if (out.count) {
        out.mean_abs = static_cast<long double>(sum) / out.count;
    }
    return out;
}

} // namespace

Difference compare(const View &actual, const View &reference, Tolerance tolerance,
                   const std::stop_token &stop) {
    const auto [atol, rtol, nan] = tolerance;
    if (atol < 0 || rtol < 0 || !std::isfinite(atol) || !std::isfinite(rtol)) {
        throw std::invalid_argument("Invalid tensor tolerance");
    }
    // Very large virtual broadcasts can exceed the integer accumulator.
    if (actual.dtype() == DType::u8 && reference.dtype() == DType::u8 &&
        actual.layout().size() <= UINT64_MAX / 255) {
        return compare_bytes(actual, reference, tolerance, stop);
    }
    Difference out;
    out.count = actual.layout().size();
    blocks(
        actual, reference,
        [&](Block v) {
            visit(actual.dtype(), [&]<class A> {
                visit(reference.dtype(), [&]<class B> {
                    for (std::size_t i = 0; i < v.count; ++i) {
                        const auto a =
                            load<A>(actual.storage().data() + (v.a + i * v.da) * sizeof(A));
                        const auto b =
                            load<B>(reference.storage().data() + (v.b + i * v.db) * sizeof(B));
                        const long double x = a, y = b;
                        bool equal;
                        if (!std::isfinite(x) || !std::isfinite(y)) {
                            equal = x == y || (nan && std::isnan(x) && std::isnan(y));
                        } else {
                            const auto d = distance(a, b);
                            if (!std::isfinite(d)) {
                                throw std::range_error("Tensor difference overflow");
                            }
                            out.max_abs = std::max(out.max_abs, d);
                            out.mean_abs += (d - out.mean_abs) / ++out.finite_pairs;
                            equal = d <= atol + rtol * std::abs(y);
                        }
                        if (!equal) {
                            ++out.mismatches;
                            if (!out.first) {
                                out.first = v.first + i;
                            }
                        }
                    }
                });
            });
        },
        stop);
    return out;
}

} // namespace didpix::tensor
