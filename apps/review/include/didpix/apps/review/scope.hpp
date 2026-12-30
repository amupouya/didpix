#pragma once

/// @file
/// @brief Pin eligibility and correlated samples to one dataset revision.

#include <didpix/data/group.hpp>

namespace didpix::apps::review {

enum class Partition { unknown, train, validation, test };
enum class Exclusion { none, partition, locked, access, approved, quarantine };

/// One row per sample. A primary category and source define the ranking
/// cohort. Access and partition default to unresolved and therefore excluded.
struct Sample {
    data::Ref ref;
    std::optional<ann::ClassId> category;
    data::Id source;
    Partition partition = Partition::unknown;
    bool allowed = false, locked = false, approved = false, quarantined = false;
};

/// Return the first policy exclusion, independent of grouping.
[[nodiscard]] Exclusion exclusion(const Sample &sample) noexcept;

struct Member {
    Sample sample;
    data::Ref group;
    Exclusion exclusion;
};

/// Group confirmed duplicate and burst links. Omitted links make singleton
/// groups. Excluded members remain visible in the report but cannot be queued.
class Scope {
public:
    Scope(data::Version snapshot, std::span<const Sample> samples,
          std::span<const data::Membership> links = {}, data::Limits limits = {});

    [[nodiscard]] data::Version snapshot() const noexcept { return snapshot_; }

    [[nodiscard]] std::span<const Member> members() const & noexcept { return members_; }

    std::span<const Member> members() const && = delete;

    [[nodiscard]] std::size_t eligible() const noexcept { return eligible_; }

    [[nodiscard]] std::size_t index(data::Ref ref) const;
    [[nodiscard]] std::vector<data::Ref> expand(data::Ref ref, data::Limits limits = {}) const;

private:
    data::Version snapshot_;
    std::vector<Member> members_;
    std::size_t eligible_ = 0;
};

} // namespace didpix::apps::review
