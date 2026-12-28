#pragma once

#include <didpix/data/sample.hpp>

namespace didpix::data {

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

struct Group {
    Relation kind;
    Id space, id;
    auto operator<=>(const Group &) const = default;
};

struct Membership {
    Group group;
    Ref member;
    Id evidence;
    bool confirmed = true;
    std::optional<double> confidence;
    bool operator==(const Membership &) const = default;
};

struct Link {
    Ref from, to;
    Group group;
    Id from_evidence, to_evidence;
};

struct Unit {
    Ref member, leader;
    auto operator<=>(const Unit &) const = default;
};

/// Prepared hard links. The witness forest retains real membership edges.
class Components {
public:
    Components(std::span<const Ref> keys, std::span<const Membership> facts,
               std::span<const Relation> hard, Limits = {});
    std::span<const Unit> units() const & { return units_; }
    std::span<const Unit> units() const && = delete;
    Ref leader(Ref key) const;
    std::vector<Ref> expand(std::span<const Ref>, Limits = {}) const;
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
    Groups(std::span<const Ref> keys, std::span<const Membership> facts, Limits = {});
    std::span<const Membership> members(Group) const &;
    std::span<const Membership> members(Group) const && = delete;
    std::span<const Membership> groups(Ref) const &;
    std::span<const Membership> groups(Ref) const && = delete;
    std::vector<Ref> overlap(Group a, Group b, Limits = {}) const;
    Components components(std::span<const Relation> hard, Limits = {}) const;
    std::span<const Membership> facts() const & { return forward_; }
    std::span<const Membership> facts() const && = delete;

private:
    std::vector<Ref> keys_;
    std::vector<Membership> forward_, reverse_;
};

} // namespace didpix::data
