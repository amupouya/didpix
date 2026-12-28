#include <didpix/tensor/cast.hpp>
#include <didpix/tensor/copy.hpp>
#include <cmath>
#include <limits>
#include <utility>
namespace didpix::tensor {
namespace {
template <class T, class U> T convert(U value, Overflow policy) {
    using Limits = std::numeric_limits<T>;
    if constexpr (std::is_same_v<T, F16>)
        return half(static_cast<double>(value));
    else if constexpr (std::is_same_v<T, BF16>)
        return bfloat(static_cast<double>(value));
    else if constexpr (std::is_same_v<T, Boolean>) {
        if constexpr (std::is_floating_point_v<U>)
            if (std::isnan(value))
                throw std::range_error("NaN to bool");
        return {static_cast<std::uint8_t>(value != 0)};
    } else if constexpr (std::is_floating_point_v<T>) {
        return static_cast<T>(value);
    } else {
        bool below, above;
        if constexpr (std::is_integral_v<U>) {
            below = std::cmp_less(value, Limits::lowest());
            above = std::cmp_greater(value, Limits::max());
        } else {
            if (std::isnan(value))
                throw std::range_error("NaN to integer");
            // Compare against a power of two, since INT64_MAX and UINT64_MAX
            // are not representable in binary64.
            const auto upper = std::ldexp(U{1}, Limits::digits);
            value = std::trunc(value);
            below = value < (std::is_signed_v<T> ? -upper : U{0});
            above = value >= upper;
        }
        if (!below && !above)
            return static_cast<T>(value);
        if (policy == Overflow::reject)
            throw std::range_error("Integer cast out of range");
        return below ? Limits::lowest() : Limits::max();
    }
}
} // namespace
void cast(const View &source, const Writable &dest, Overflow policy, const std::stop_token &stop) {
    if (policy != Overflow::reject && policy != Overflow::saturate)
        throw std::invalid_argument("Unknown cast policy");
    if (source.dtype() == dest.dtype())
        return copy(source, dest, stop);
    visit(source.dtype(), [&]<class S> {
        visit(dest.dtype(), [&]<class D> {
            blocks(
                source, dest,
                [&](Block v) {
                    for (std::size_t j = 0; j < v.count; ++j) {
                        const auto value =
                            load<S>(source.storage().data() + (v.a + j * v.da) * sizeof(S));
                        const auto out = convert<D>(value, policy);
                        std::memcpy(dest.storage().data() + (v.b + j * v.db) * sizeof(D), &out,
                                    sizeof(D));
                    }
                },
                stop);
        });
    });
}
} // namespace didpix::tensor
