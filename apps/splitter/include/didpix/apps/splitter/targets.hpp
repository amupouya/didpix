#pragma once

/// @file
/// @brief Apportion integer sample and class totals without floating-point rounding.

#include <didpix/data/sample.hpp>

namespace didpix::apps::splitter {

struct Weight {
    data::Id partition;
    std::uint32_t weight;
};

struct Target {
    data::Id partition, count;
    double ratio;
    bool operator==(const Target &) const = default;
};

/// Distribute the remainder by largest fraction, breaking ties by partition ID.
/// Weights must have a nonzero sum fitting uint32_t. Results are in ID order.
/// A zero share is a preference. Use a ban or capacity for a hard limit.
[[nodiscard]] std::vector<Target> targets(data::Id total, std::span<const Weight> weights,
                                          data::Limits limits = {});
} // namespace didpix::apps::splitter
