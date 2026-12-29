#pragma once

/// @file
/// @brief Review history, independent opinions and explicit adjudication.

#include <didpix/ann/object.hpp>

namespace didpix::ann {

/// Approval belongs to a particular revision of an object.
enum class Stage : std::uint8_t { draft, submitted, approved, returned };

/// The author's role determines which review actions are permitted.
enum class Role : std::uint8_t { annotator, reviewer, adjudicator };

/// Submission and approval events are independent of individual finding dispositions.
enum class Verdict : std::uint8_t {
    submit,
    approve,
    return_issue,
    confirm,
    correct,
    reject,
    defer,
    adjudicate
};

/// A decision with explicit target, pass, author and optional supporting evidence.
struct ReviewEvent {
    ObjectKey target;
    std::uint64_t pass, author;
    Role role;
    std::int64_t time;
    Verdict verdict;
    std::string reason, comment;
    std::optional<std::uint64_t> anchor = {}, evidence = {}, model = {};
};

/// Append-only events across revisions. Finding dispositions are independent
/// of approval. A revision transition starts a new draft and retains the log.
class Review {
public:
    /// Start a draft for the supplied object revision.
    explicit Review(ObjectKey target) : target_(target) {}

    [[nodiscard]] ObjectKey target() const noexcept { return target_; }

    [[nodiscard]] Stage stage() const noexcept { return stage_; }

    /// Approval of an earlier revision cannot authorize the supplied key.
    [[nodiscard]] bool approved(ObjectKey key) const noexcept {
        return target_ == key && stage_ == Stage::approved;
    }

    [[nodiscard]] std::span<const ReviewEvent> events() const & noexcept { return events_; }

    std::span<const ReviewEvent> events() const && = delete;

    /// Validate the event against the current target and append it to the audit trail.
    void record(ReviewEvent event);

    /// Start a new draft for a newer revision while retaining earlier events.
    void revise(ObjectKey next);

private:
    ObjectKey target_;
    Stage stage_ = Stage::draft;
    std::vector<ReviewEvent> events_;
};

/// One independent opinion per pass on an externally matched item.
/// A missing label is an explicit vote for absence, not an abstention.
struct Opinion {
    ObjectKey target;
    std::uint64_t pass, author;
    std::optional<std::uint64_t> label;
    std::uint64_t evidence;
};

/// An absent label is a vote for absence and contributes to the count.
struct Vote {
    std::optional<std::uint64_t> label;
    std::size_t count;
};

/// Preserve ties and disagreement independently of the optional reference comparison.
struct Consensus {
    std::vector<Vote> votes;
    bool tied, conflict;
    std::optional<bool> agrees_with_reference;
};

/// Return all counts, most votes first, ties by label. The reference
/// supplies comparison evidence and never votes. No approval is implied.
[[nodiscard]] Consensus compare(std::span<const Opinion> passes,
                                std::optional<Opinion> reference = {});

/// Keep the original passes alongside the adjudicator's selected evidence.
struct Adjudication {
    std::vector<Opinion> originals;
    ReviewEvent decision;
    std::uint64_t selected_pass;
};

/// Validate the selected pass and record the adjudication without discarding other opinions.
[[nodiscard]] Adjudication adjudicate(std::span<const Opinion> passes, ReviewEvent decision,
                                      std::uint64_t selected_pass);

} // namespace didpix::ann
