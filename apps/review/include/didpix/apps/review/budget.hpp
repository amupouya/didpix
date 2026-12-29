#pragma once

/// @file
/// @brief Translate review time or count into work and independent audit slots.

#include <cstddef>
#include <cstdint>
#include <span>

namespace didpix::apps::review {

/// Audit share in basis points. The slot count is capped by eligibility.
struct Budget {
    std::size_t count;
    unsigned audit_bp = 1000;
    std::uint64_t time_ms = 0;
    bool operator==(const Budget &) const = default;
};

struct Slots {
    std::size_t total, audit;

    [[nodiscard]] std::size_t work() const noexcept { return total - audit; }
};

/// Use the arithmetic mean rounded up to a whole millisecond per item.
[[nodiscard]] Budget estimate(std::uint64_t time_ms, std::span<const std::uint64_t> durations_ms,
                              unsigned audit_bp = 1000);
/// An explicit whole-number rate in reviews per hour.
[[nodiscard]] Budget at_rate(std::uint64_t time_ms, std::uint32_t hourly, unsigned audit_bp = 1000);
[[nodiscard]] Slots slots(Budget budget, std::size_t eligible);

} // namespace didpix::apps::review
