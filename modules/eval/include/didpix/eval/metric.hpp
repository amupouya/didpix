#pragma once

/// @file
/// @brief Count-based measures with explicit undefined outcomes.

#include <cstdint>
#include <optional>
#include <span>

namespace didpix::eval {
using Id = std::uint64_t;
/// The reason for an absent measurement travels with the result.
enum class Missing {
    none,
    no_predictions,
    no_references,
    empty_union,
    no_samples,
    no_matches,
    no_classes,
    no_confidence
};

struct Metric {
    std::optional<double> value;
    Missing reason;
};

[[nodiscard]] Metric ratio(long double numerator, long double denominator, Missing missing);

struct Counts {
    uint64_t tp = 0, fp = 0, fn = 0;
    bool operator==(const Counts &) const = default;
};

struct Rates {
    Metric precision, recall, f1, iou;
};

/// Compute F1 directly from counts so a complete miss scores zero.
[[nodiscard]] Rates rates(Counts counts);
/// Average defined terms only. Report absence if every term is undefined.
[[nodiscard]] Metric mean(std::span<const Metric> measures);
/// Reject NaN and values outside the inclusive unit interval.
void check_unit(double value);
} // namespace didpix::eval
