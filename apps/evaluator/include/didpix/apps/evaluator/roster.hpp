#pragma once

/// @file
/// @brief Map dataset-qualified sample revisions to stable local evaluation keys.

#include <didpix/data/sample.hpp>
#include <didpix/eval/slice.hpp>
#include <didpix/eval/threshold.hpp>

namespace didpix::apps::evaluator {

/// One entry per source, including images without objects. A revision pins
/// the input media, while label revisions are stored separately.
struct Source {
    data::Ref ref;
    data::Id scene, source;
    std::optional<data::Version> calibration = {};
    std::optional<scene::Time> time = {};
    bool operator==(const Source &) const = default;
};

class Roster {
public:
    /// Include every member of one split, in any order. Local IDs are
    /// canonical within this roster and must never be persisted alone.
    Roster(data::Version cohort, eval::Split split, std::vector<Source> sources,
           data::Limits limits = {});

    [[nodiscard]] data::Version cohort() const noexcept { return cohort_; }

    [[nodiscard]] eval::Split split() const noexcept { return split_; }

    [[nodiscard]] size_t size() const noexcept { return sources_.size(); }

    [[nodiscard]] Source source(eval::Id local) const;
    [[nodiscard]] eval::Id id(data::Ref sample) const;

    [[nodiscard]] std::span<const eval::Sample> samples() const & noexcept { return samples_; }

    std::span<const eval::Sample> samples() const && = delete;
    /// Compare logical identities even if the media revisions differ.
    [[nodiscard]] bool intersects(const Roster &other) const noexcept;

private:
    data::Version cohort_;
    eval::Split split_;
    std::vector<Source> sources_;
    std::vector<eval::Sample> samples_;
};

} // namespace didpix::apps::evaluator
