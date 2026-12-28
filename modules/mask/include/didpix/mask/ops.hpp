#pragma once

/// @file
/// @brief Boolean set operations and exact foreground counts.

#include <didpix/mask/runs.hpp>

namespace didpix::mask {

/// Binary set operations. Subtraction is left minus right.
enum class Op : std::uint8_t { unite, intersect, subtract, exclusive };

/// Counts partitioning the foreground union. No score or empty-set policy.
struct Counts {
    std::uint64_t left_only = 0, both = 0, right_only = 0;
    bool operator==(const Counts &) const = default;
};

/// Equal shapes required. Dense destinations are disjoint from both inputs.
/// A failure invalidates the entire destination, including earlier rows.
void combine(const Dense &a, const Dense &b, Op op, const Writable &output,
             const std::stop_token &stop = {});

/// Complement every logical cell within the grid.
void invert(const Dense &a, const Writable &output, const std::stop_token &stop = {});

/// Count exclusive and shared cells without constructing a result mask.
[[nodiscard]] Counts tally(const Dense &a, const Dense &b, const std::stop_token &stop = {});

/// Merge sorted spans without materializing background cells. The cap applies
/// to the canonical result after touching intervals have been joined.
[[nodiscard]] Runs combine(const Runs &a, const Runs &b, Op op, std::size_t max_runs,
                           const std::stop_token &stop = {});

/// Emit background gaps as foreground runs within the original shape.
[[nodiscard]] Runs invert(const Runs &a, std::size_t max_runs, const std::stop_token &stop = {});

/// Count shared and exclusive intervals by their cell lengths.
[[nodiscard]] Counts tally(const Runs &a, const Runs &b, const std::stop_token &stop = {});

} // namespace didpix::mask
