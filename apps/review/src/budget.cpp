#include <didpix/apps/review/budget.hpp>
#include <algorithm>
#include <limits>
#include <stdexcept>

namespace didpix::apps::review {

namespace {

Budget checked(std::uint64_t count, unsigned audit, std::uint64_t ms) {
    if (audit > 10000) {
        throw std::invalid_argument("Invalid audit share");
    }
    if (count > std::numeric_limits<size_t>::max()) {
        throw std::overflow_error("Budget exceeds platform limit");
    }
    return {static_cast<size_t>(count), audit, ms};
}

} // namespace

Budget estimate(std::uint64_t ms, std::span<const std::uint64_t> durations, unsigned audit) {
    if (durations.empty()) {
        throw std::invalid_argument("Missing review history");
    }
    std::uint64_t sum = 0;
    for (auto d : durations) {
        if (!d) {
            throw std::invalid_argument("Zero review duration");
        }
        if (d > UINT64_MAX - sum) {
            throw std::overflow_error("History duration overflow");
        }
        sum += d;
    }
    auto average = sum / durations.size() + (sum % durations.size() != 0);
    return checked(ms / average, audit, ms);
}

Budget at_rate(std::uint64_t ms, std::uint32_t hourly, unsigned audit) {
    if (!hourly) {
        throw std::invalid_argument("Missing review rate");
    }
    constexpr std::uint64_t hour = 3600000;
    auto extra = (ms % hour) * hourly / hour;
    if (ms / hour > (UINT64_MAX - extra) / hourly) {
        throw std::overflow_error("Review count overflow");
    }
    return checked(ms / hour * hourly + extra, audit, ms);
}

Slots slots(Budget budget, size_t eligible) {
    auto n = std::min(budget.count, eligible);
    if (budget.audit_bp > 10000) {
        throw std::invalid_argument("Invalid audit share");
    }
    return {n, n / 10000 * budget.audit_bp + (n % 10000) * budget.audit_bp / 10000};
}

} // namespace didpix::apps::review
