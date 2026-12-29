#pragma once

/// @file
/// @brief Deterministic validation of caller-proposed dataset partitions.

#include <didpix/data/sample.hpp>
#include <didpix/data/group.hpp>
#include <didpix/data/lineage.hpp>

namespace didpix::data {

/// A closed partition freezes its entire membership, including additions.
struct Partition {
    Id id;
    bool closed = false;
    std::size_t capacity = Limits::unlimited;
    int order = 0;
};

/// Compare a proposed destination with the previous assignment. Missing means unassigned.
struct Assignment {
    Ref member;
    std::optional<Id> previous, assigned;
    bool fixed = false, excluded = false;
    std::optional<Window> interval;
    std::optional<Id> timebase;
    bool operator==(const Assignment &) const = default;
};

/// Forbid a destination for the entire indivisible unit containing this member.
struct Forbid {
    Ref member;
    Id partition;
};

/// Class contribution supplied in the counting unit used by the quota.
struct Support {
    Ref member;
    Id label;
    Id count;
};

/// Inclusive bounds on total support for one class in one partition.
struct Quota {
    Id partition, label;
    Id minimum, maximum;
};

/// Borrowed constraints. Chronological comparisons require comparable time bases.
struct Rules {
    std::span<const Partition> partitions;
    std::span<const Relation> hard;
    std::span<const Forbid> banned;
    std::span<const Support> support;
    std::span<const Quota> quotas;
    bool chronological = false;
    Id gap = 0;
};

/// Reasons a candidate fails validation or cannot be certified from the available evidence.
enum class Violation {
    unassigned,
    excluded,
    fixed,
    closed,
    forbidden,
    overlap,
    lock_conflict,
    unknown_origin,
    capacity,
    quota,
    unknown_time,
    chronology,
    no_destination
};

/// A violation with optional related member, partition and class witnesses.
struct Conflict {
    Violation kind;
    Ref member;
    std::optional<Ref> witness;
    std::optional<Id> partition, label;
};

/// Observed membership and remaining capacity after evaluating the candidate.
struct Count {
    Id partition;
    std::size_t assigned, remaining;
};

/// Checked sum of class support within one partition.
struct Total {
    Id partition, label, count;
};

/// Feasible destination constraints for one connected component.
struct Destination {
    Ref leader;
    std::optional<Id> forced;
    bool blocked;
    std::size_t size;
};

/// Violations count every failure even when detailed witnesses are capped.
struct SplitReport {
    std::vector<Destination> units;
    std::vector<Count> counts;
    std::vector<Total> totals;
    std::vector<Ref> changed;
    std::vector<Conflict> issues;
    std::size_t violations = 0;
    bool complete = true;

    /// Only complete evidence with zero violations certifies a candidate.
    bool valid() const { return complete && !violations; }
};

/// Candidate assignments are supplied by the caller. No randomization or automatic moves.
/// Previous assignments are retained under fixed locks and closed partition membership.
class Split {
public:
    /// Check supplied assignments without moving members or choosing an allocation strategy.
    Split(std::span<const Assignment>, std::span<const Membership>, const Lineage *, Rules,
          Limits = {});

    const SplitReport &report() const & { return report_; }

    const SplitReport &report() const && = delete;

    /// Inspect the group or ancestry links responsible for an indivisible unit.
    const Components &components() const & { return units_; }

    const Components &components() const && = delete;

    /// Check local destination constraints. Global quotas and chronology require a full report.
    bool eligible(Ref member, Id partition) const;

private:
    SplitReport report_;
    Components units_;
    std::vector<Partition> partitions_;
    std::vector<Ref> excluded_;
    std::vector<std::pair<Ref, Id>> blocked_, grandfathered_;
};

} // namespace didpix::data
