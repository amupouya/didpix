#pragma once

/// @file
/// @brief Read-only correction previews and portable review selections.

#include <didpix/apps/doctor/shapes.hpp>
#include <didpix/data/select.hpp>

namespace didpix::apps::doctor {

/// A nonempty clip is a proposal only. The host must recheck the original
/// sample, shape and bounds before publishing any approved edit.
struct Clip {
    data::Version snapshot;
    data::Ref sample;
    Box before;
    geo::XYXY window, after;
    double retained;
};

/// Require the original finding, sample and object revisions. An empty
/// intersection requires human review and never becomes a deletion.
[[nodiscard]] std::optional<Clip> preview(const Report &report, std::size_t finding,
                                          data::Ref sample, const Box &current, geo::XYXY bounds);

/// Indices in the immutable source document. Keep distinct uncertainty
/// states for human review, even if the class and object IDs coincide.
struct Repetition {
    data::Ref sample;
    data::Label value;
    std::size_t keep, remove;
};

[[nodiscard]] std::vector<Repetition> repetitions(const Report &report, const data::Sample &sample,
                                                  data::Limits limits = {});

struct Queue {
    data::Selection samples;
    std::vector<std::size_t> unbound;
    bool complete;
};

/// Select both ends of a conflict in severity order. Retain the finding
/// indices of dataset-wide and orphan issues that cannot name a sample.
[[nodiscard]] Queue review(const Report &report, Severity minimum = Severity::warning,
                           data::Limits limits = {});

} // namespace didpix::apps::doctor
