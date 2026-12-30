#pragma once

/// @file
/// @brief Bind human dispositions to exact finding evidence and correction revisions.

#include <didpix/apps/review/match.hpp>
#include <didpix/ann/review.hpp>
#include <didpix/eval/confusion.hpp>

namespace didpix::apps::review {

enum class Issue { missing, extra, category, geometry, confidence, disagreement, spatial };

/// For missing objects target is the pinned candidate identity. The optional
/// evaluation cell belongs to this sample and its original element.
struct Finding {
    data::Id id;
    data::Version snapshot;
    data::Ref sample;
    data::Version document;
    ann::ObjectKey target;
    Issue issue;
    std::optional<Box> before = {};
    std::optional<data::Version> model = {};
    std::optional<eval::Observation> cell = {};
    std::optional<data::Id> anchor = {};
    std::optional<Thresholds> thresholds = {};
    /// Whether the original screening policy flagged this issue before review.
    std::optional<bool> flagged = {};
};

/// The host supplies the exact result. Absence of after represents removal.
/// The decision itself cannot write a label or grant approval.
struct Correction {
    data::Version snapshot;
    data::Ref sample;
    data::Version document;
    std::optional<Box> after;
};

class Decision {
public:
    Decision(Finding finding, ann::ReviewEvent event, std::optional<Correction> result = {});

    [[nodiscard]] const Finding &finding() const & noexcept { return finding_; }

    const Finding &finding() const && = delete;

    [[nodiscard]] const ann::ReviewEvent &event() const & noexcept { return event_; }

    const ann::ReviewEvent &event() const && = delete;

    [[nodiscard]] const std::optional<Correction> &result() const & noexcept { return result_; }

    const std::optional<Correction> &result() const && = delete;
    /// Apply the disposition to a copy of the exact prior review. A corrected
    /// object starts a new draft and retains the original event sequence.
    [[nodiscard]] ann::Review history(ann::Review prior) const;

private:
    Finding finding_;
    ann::ReviewEvent event_;
    std::optional<Correction> result_;
};

} // namespace didpix::apps::review
