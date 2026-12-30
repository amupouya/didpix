#include <didpix/tensor/compare.hpp>
#include <didpix/tensor/cast.hpp>
#include <algorithm>
#include <cmath>
#include <cstring>

namespace didpix::tensor {

Stats stats(const View &source, const std::stop_token &stop) {
    Stats out;
    long double mean = 0, m2 = 0;
    visit(source.dtype(), [&]<class T> {
        blocks(
            source, source,
            [&](Block v) {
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

// A matching byte range adds zero distances. Before the first difference
// the mean stays exactly zero. After it, retain every rounded update in
// logical order, even when the entire remainder of a block matches.
void consume_equal(Block &v, const std::byte *a, const std::byte *b, Difference &out) {
    std::size_t n = 0;
    while (n < v.count) {
        const auto step = std::min<std::size_t>(256, v.count - n);
        if (std::memcmp(a + n, b + n, step) != 0) {
            break;
        }
        n += step;
    }
    if (out.max_abs == 0) {
        out.finite_pairs += n;
    } else {
        for (std::size_t i = 0; i < n; ++i) {
            out.mean_abs += (0.L - out.mean_abs) / ++out.finite_pairs;
        }
    }
    v.first += n;
    v.a += n;
    v.b += n;
    v.count -= n;
}

} // namespace

Difference compare(const View &actual, const View &reference, Tolerance tolerance,
                   const std::stop_token &stop) {
    const auto [atol, rtol, nan] = tolerance;
    if (atol < 0 || rtol < 0 || !std::isfinite(atol) || !std::isfinite(rtol)) {
        throw std::invalid_argument("Invalid tensor tolerance");
    }
    Difference out;
    out.count = actual.layout().size();
    // Floats and booleans still require NaN and representation checks.
    const bool bytes = actual.dtype() == DType::u8 && reference.dtype() == DType::u8;
    blocks(
        actual, reference,
        [&](Block v) {
            if (bytes && v.da == 1 && v.db == 1) {
                consume_equal(v, actual.storage().data() + v.a, reference.storage().data() + v.b,
                              out);
                if (!v.count) {
                    return;
                }
            }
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
