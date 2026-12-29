#pragma once

/// @file
/// @brief Conversion from rational sensor ticks to scene time in nanoseconds.

#include <cstdint>
#include <span>

namespace didpix::scene {

/// Signed nanoseconds in the scene time base. Raw device ticks are
/// retained separately so normalization never destroys source timing.
using Time = std::int64_t;

/// Absolute distance across the entire signed timeline.
[[nodiscard]] std::uint64_t gap(Time a, Time b) noexcept;

/// Each tick is numerator / denominator seconds. Round each absolute
/// reading to the nearest nanosecond (ties away from zero), then add offset.
class Clock {
public:
    /// Specify seconds per tick as a rational number and the clock offset in nanoseconds.
    Clock(std::uint32_t numerator = 1, std::uint32_t denominator = 1000000000, Time offset_ns = 0);

    [[nodiscard]] std::uint32_t numerator() const noexcept { return num_; }

    [[nodiscard]] std::uint32_t denominator() const noexcept { return den_; }

    [[nodiscard]] Time offset() const noexcept { return offset_; }

    /// Map one raw sensor tick into the shared scene time base.
    [[nodiscard]] Time stamp(std::int64_t tick) const;

    /// Equal, disjoint spans. Discard output on overflow.
    void stamp(std::span<const std::int64_t> ticks, std::span<Time> result) const;
    bool operator==(const Clock &) const = default;

private:
    std::uint32_t num_, den_;
    Time offset_;
};

} // namespace didpix::scene
