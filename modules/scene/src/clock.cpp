#include <didpix/scene/clock.hpp>
#include <didpix/buf/access.hpp>
#include <limits>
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
    for (std::size_t i = 0; i < ticks.size(); ++i) {
        result[i] = stamp(ticks[i]);
    }
}

} // namespace didpix::scene
