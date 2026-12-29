#pragma once

/// @file
/// @brief Choose reproducible, whole-group assignments with bounded constraint search.

#include <didpix/apps/splitter/groups.hpp>
#include <didpix/apps/splitter/locks.hpp>
#include <didpix/apps/splitter/targets.hpp>

namespace didpix::apps::splitter {

/// Only immutable source evidence is borrowed, for the duration of allocate().
/// Set rules.hard for videos, subjects, drives, synchronized views or ancestry.
/// Each active member contributes one sample and its supplied class support.
struct Request {
    std::span<const data::Assignment> members;
    std::span<const Weight> weights;
    data::Rules rules;
    std::span<const data::Membership> facts = {};
    const data::Lineage *lineage = nullptr;
};

struct Options {
    data::Id seed = 0;
    bool preserve = true, stratified = false;
    std::optional<double> similarity = {};
    /// Extra placements beyond one full traversal. Zero allows a greedy pass.
    size_t retries = 4096;
    data::Limits limits = {.rows = 1u << 24, .bytes = 512u << 20, .output = 1u << 24};
};

/// Matched refers to integer sample targets. Class balance is a preference
/// unless explicit quota bounds make it a hard requirement.
enum class Status { matched, approximate, infeasible, exhausted, incomplete };

/// Counts describe rejected search choices, not distinct samples. The
/// optional label identifies a proven contradiction in total class support.
struct Constraints {
    std::optional<data::Id> impossible_label;
    bool insufficient_capacity = false;
    size_t capacity = 0, chronology = 0, quota = 0, restricted = 0;
};

struct Allocation {
    data::Id seed;
    Status status;
    size_t attempts;
    bool limited;
    Constraints constraints;
    std::optional<data::Ref> unknown_time;
    std::vector<Target> desired;
    Groups groups;
    std::vector<data::Assignment> rows;
    data::Split check;

    /// A valid approximation may miss the preferred ratios.
    [[nodiscard]] bool valid() const noexcept {
        return (status == Status::matched || status == Status::approximate) &&
               check.report().valid();
    }
};

/// Return a checked proposal in stable ID order. A failed search keeps the
/// original assignments as a diagnostic preview. No locks are relaxed.
[[nodiscard]] Allocation allocate(const Request &request, const Options &options = {});
} // namespace didpix::apps::splitter
