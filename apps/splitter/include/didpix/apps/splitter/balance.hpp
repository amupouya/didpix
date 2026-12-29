#pragma once

/// @file
/// @brief Aggregate sparse class evidence and score reversible multi-label placements.

#include <didpix/apps/splitter/locks.hpp>
#include <didpix/apps/splitter/targets.hpp>

namespace didpix::apps::splitter {

/// Positive gain reduces squared deviation from the target class share.
/// Quota gain measures newly covered minimum support in the caller's units.
struct Gain {
    double quota = 0, balance = 0;
};

/// Reversible support counters. Unit indices follow SplitReport::units,
/// partition indices follow the sorted target table. No per-trial allocations.
class Balance {
public:
    Balance(const Initial &initial, std::span<const Target> shares,
            std::span<const data::Support> support, std::span<const data::Quota> quotas,
            data::Limits limits = {});

    /// Total support of the rarest represented label, or UINT64_MAX if unlabeled.
    [[nodiscard]] data::Id rarity(size_t unit) const;
    /// No gain is returned if a hard maximum would be exceeded.
    [[nodiscard]] std::optional<Gain> gain(size_t unit, size_t partition) const;

    /// A witness when no allocation can satisfy the aggregated class bounds.
    [[nodiscard]] std::optional<data::Id> impossible() const noexcept { return impossible_; }

    void place(size_t unit, size_t partition);
    void undo(size_t unit);

    [[nodiscard]] bool satisfied() const noexcept { return !missing_; }

private:
    struct Item {
        size_t unit, label;
        data::Id count;
    };

    struct Cell {
        data::Id count = 0, min = 0, max = UINT64_MAX;
    };

    std::vector<Item> items_;
    std::vector<size_t> first_, placed_;
    std::vector<data::Id> totals_;
    std::vector<double> ratios_;
    std::vector<Cell> cells_;
    size_t missing_ = 0;
    std::optional<data::Id> impossible_;

    [[nodiscard]] std::span<const Item> entries(size_t unit) const;
    void update(size_t unit, size_t partition, bool add);
};
} // namespace didpix::apps::splitter
