#pragma once

#include <didpix/data/sample.hpp>
#include <didpix/data/group.hpp>
#include <didpix/data/lineage.hpp>

namespace didpix::data {

struct Partition {
    Id id;
    bool closed = false;
    std::size_t capacity = Limits::unlimited;
    int order = 0;
};

struct Assignment {
    Ref member;
    std::optional<Id> previous, assigned;
    bool fixed = false, excluded = false;
    std::optional<Window> interval;
    std::optional<Id> timebase;
    bool operator==(const Assignment &) const = default;
};

struct Forbid {
    Ref member;
    Id partition;
};

struct Support {
    Ref member;
    Id label;
    Id count;
};

struct Quota {
    Id partition, label;
    Id minimum, maximum;
};

struct Rules {
    std::span<const Partition> partitions;
    std::span<const Relation> hard;
    std::span<const Forbid> banned;
    std::span<const Support> support;
    std::span<const Quota> quotas;
    bool chronological = false;
    Id gap = 0;
};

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

struct Conflict {
    Violation kind;
    Ref member;
    std::optional<Ref> witness;
    std::optional<Id> partition, label;
};

struct Count {
    Id partition;
    std::size_t assigned, remaining;
};

struct Total {
    Id partition, label, count;
};

struct Destination {
    Ref leader;
    std::optional<Id> forced;
    bool blocked;
    std::size_t size;
};

struct SplitReport {
    std::vector<Destination> units;
    std::vector<Count> counts;
    std::vector<Total> totals;
    std::vector<Ref> changed;
    std::vector<Conflict> issues;
    std::size_t violations = 0;
    bool complete = true;
    bool valid() const { return complete && !violations; }
};

/// Candidate assignments are supplied by the caller. No randomization or automatic moves.
/// Previous assignments are retained under fixed locks and closed partition membership.
class Split {
public:
    Split(std::span<const Assignment>, std::span<const Membership>, const Lineage *, Rules,
          Limits = {});
    const SplitReport &report() const & { return report_; }
    const SplitReport &report() const && = delete;
    const Components &components() const & { return units_; }
    const Components &components() const && = delete;
    bool eligible(Ref member, Id partition) const;

private:
    SplitReport report_;
    Components units_;
    std::vector<Partition> partitions_;
    std::vector<Ref> excluded_;
    std::vector<std::pair<Ref, Id>> blocked_, grandfathered_;
};

} // namespace didpix::data
