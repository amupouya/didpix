#pragma once

/// @file
/// @brief Overlapping dataset memberships and auditable hard constraints.

#include <didpix/data/sample.hpp>

namespace didpix::data {

/// Relation kinds are independent until a caller selects them as hard constraints.
enum class Relation {
    video,
    capture,
    scene,
    session,
    drive,
    location,
    subject,
    track,
    views,
    duplicate,
    custom,
    ancestry
};

/// A group ID is scoped by both its relation kind and its namespace.
struct Group {
    Relation kind;
    Id space, id;
    auto operator<=>(const Group &) const = default;
};

/// Preserve the evidence behind a link. Unconfirmed candidates never force a merge.
struct Membership {
    Group group;
    Ref member;
    Id evidence;
    bool confirmed = true;
    std::optional<double> confidence;
    bool operator==(const Membership &) const = default;
};

/// One step in an explanation, with evidence for both endpoints.
struct Link {
    Ref from, to;
    Group group;
    Id from_evidence, to_evidence;
};

/// One member and the minimum stable reference of its connected component.
struct Unit {
    Ref member, leader;
    auto operator<=>(const Unit &) const = default;
};

/// Prepared hard links. The witness forest retains real membership edges.
class Components {
public:
    /// Join confirmed links of the selected kinds, retaining isolated keys as singleton units.
    Components(std::span<const Ref> keys, std::span<const Membership> facts,
               std::span<const Relation> hard, Limits = {});

    std::span<const Unit> units() const & { return units_; }

    std::span<const Unit> units() const && = delete;

    /// Resolve an exact member revision to its deterministic component representative.
    Ref leader(Ref key) const;

    /// Return the union of all touched components in stable member order.
    std::vector<Ref> expand(std::span<const Ref>, Limits = {}) const;

    /// Return a witness chain, an empty chain for self, or no value for disconnected keys.
    std::optional<std::vector<Link>> path(Ref from, Ref to, Limits = {}) const;

private:
    std::vector<Unit> units_;
    std::vector<std::size_t> leaders_;
    std::vector<Link> edges_;
    std::size_t index(Ref key) const;
};

/// Memberships from one dataset revision. Candidate links remain inspectable.
class Groups {
public:
    /// Index memberships in both directions. Conflicting copies of one fact are invalid.
    Groups(std::span<const Ref> keys, std::span<const Membership> facts, Limits = {});

    /// Enumerate evidence rows for a group, including unconfirmed candidates.
    std::span<const Membership> members(Group) const &;
    std::span<const Membership> members(Group) const && = delete;

    /// Enumerate all memberships of the specified sample revision.
    std::span<const Membership> groups(Ref) const &;
    std::span<const Membership> groups(Ref) const && = delete;

    /// Return each common member once, regardless of repeated evidence.
    std::vector<Ref> overlap(Group a, Group b, Limits = {}) const;

    /// Build a fresh constraint graph for the requested relation kinds.
    Components components(std::span<const Relation> hard, Limits = {}) const;

    std::span<const Membership> facts() const & { return forward_; }

    std::span<const Membership> facts() const && = delete;

private:
    std::vector<Ref> keys_;
    std::vector<Membership> forward_, reverse_;
};

} // namespace didpix::data
