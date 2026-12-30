#pragma once

/// @file
/// @brief Measure checked samples and human findings separately in work and random audits.

#include <didpix/apps/review/audit.hpp>

namespace didpix::apps::review {

struct Rates {
    std::size_t visits = 0, classes = 0;
    std::uint64_t elapsed_ms = 0;
    /// Confirmed includes human corrections. A deferred issue remains unresolved.
    std::size_t confirmed = 0, corrected = 0, rejected = 0, deferred = 0;
    /// Confirmed issues without a prior flag are misses. Unknown flags are separate.
    std::size_t missed = 0, unknown = 0;
    [[nodiscard]] std::optional<double> per_hour() const noexcept;
    /// Share of resolved findings that were corrected or rejected.
    [[nodiscard]] std::optional<double> override_rate() const noexcept;
};

struct Summary {
    Rates work, audit;
    std::size_t pending;
};

/// Measure actual inspection time including clean visits. Class coverage counts
/// distinct known primary classes of inspected samples.
[[nodiscard]] Summary summary(const Audit &report, data::Limits limits = {});

struct Benchmark {
    Summary uniform, ranked;
    double gain_per_hour;
};

/// Compare finished work on the same snapshot with matching budgets, exclusions
/// and audit samples. Reject empty work or a session exceeding its time cap.
[[nodiscard]] Benchmark compare(const Audit &uniform, const Audit &ranked,
                                data::Limits limits = {});

} // namespace didpix::apps::review
