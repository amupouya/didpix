#include <didpix/scene/clock.hpp>
#include <didpix/buf/access.hpp>
#include <algorithm>
#include <limits>
#include <numeric>
#include <stdexcept>

namespace didpix::scene {

std::uint64_t gap(Time a, Time b) noexcept {
    const auto x = static_cast<std::uint64_t>(a), y = static_cast<std::uint64_t>(b);
    return a >= b ? x - y : y - x;
}

Clock::Clock(std::uint32_t numerator, std::uint32_t denominator, Time offset)
    : num_(numerator), den_(denominator), offset_(offset) {
    if (!num_ || !den_) {
        throw std::invalid_argument("Invalid clock ratio");
    }
}

Time Clock::stamp(std::int64_t tick) const {
    constexpr std::uint64_t ns = 1000000000;
    const auto limit = gap(offset_, tick < 0 ? std::numeric_limits<Time>::min()
                                             : std::numeric_limits<Time>::max());
    const auto n = gap(tick, 0);
    // Split before multiplying. The fractional products are bounded by
    // two uint32 factors, even for large epoch ticks and NTSC time bases.
    const auto whole = n / den_, part = (n % den_) * num_;
    if (whole > limit / ns / num_) {
        throw std::overflow_error("Timestamp out of range");
    }
    const auto seconds = whole * num_ + part / den_;
    const auto fraction = ((part % den_) * ns + den_ / 2) / den_;
    if (seconds > limit / ns || fraction > limit - seconds * ns) {
        throw std::overflow_error("Timestamp out of range");
    }
    const auto delta = seconds * ns + fraction;
    const auto base = static_cast<std::uint64_t>(offset_);
    return static_cast<Time>(tick < 0 ? base - delta : base + delta);
}

void Clock::stamp(std::span<const std::int64_t> ticks, std::span<Time> result) const {
    buf::check_batch(ticks, result);
    if (ticks.size() == 1) {
        result.front() = stamp(ticks.front());
        return;
    }
    // Reduce nanoseconds per tick once. For nonnegative n, rounding n*a/b
    // to nearest with ties up is floor((n*a + floor(b/2))/b). Apply the
    // sign afterwards and fall back to split products for large epochs.
    constexpr auto ns = std::uint64_t{1000000000};
    const auto divisor = std::gcd(ns * num_, std::uint64_t{den_});
    const auto a = ns * num_ / divisor;
    const auto b = den_ / divisor;
    const auto half = b / 2;
    const auto bound = (std::numeric_limits<std::uint64_t>::max() - half) / a;
    const auto positive = gap(offset_, std::numeric_limits<Time>::max());
    const auto negative = gap(offset_, std::numeric_limits<Time>::min());
    const auto base = static_cast<std::uint64_t>(offset_);
    if (b == 1 && a == 1 && !offset_) {
        std::ranges::copy(ticks, result.begin());
        return;
    }
    for (std::size_t i = 0; i < ticks.size(); ++i) {
        const auto tick = ticks[i];
        const auto n = gap(tick, 0);
        if (n > bound) {
            result[i] = stamp(tick);
            continue;
        }
        const auto delta = b == 1 ? n * a : (n * a + half) / b;
        if (delta > (tick < 0 ? negative : positive)) {
            throw std::overflow_error("Timestamp out of range");
        }
        result[i] = static_cast<Time>(tick < 0 ? base - delta : base + delta);
    }
}

} // namespace didpix::scene
