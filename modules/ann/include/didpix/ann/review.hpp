#pragma once

#include <didpix/ann/object.hpp>

namespace didpix::ann {

enum class Stage : std::uint8_t { draft, submitted, approved, returned };

enum class Role : std::uint8_t { annotator, reviewer, adjudicator };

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
    explicit Review(ObjectKey target) : target_(target) {}
    [[nodiscard]] ObjectKey target() const noexcept { return target_; }
    [[nodiscard]] Stage stage() const noexcept { return stage_; }

    [[nodiscard]] bool approved(ObjectKey key) const noexcept {
        return target_ == key && stage_ == Stage::approved;
    }
    [[nodiscard]] std::span<const ReviewEvent> events() const & noexcept { return events_; }
    std::span<const ReviewEvent> events() const && = delete;
    void record(ReviewEvent event);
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

struct Vote {
    std::optional<std::uint64_t> label;
    std::size_t count;
};

struct Consensus {
    std::vector<Vote> votes;
    bool tied, conflict;
    std::optional<bool> agrees_with_reference;
};

/// Return all counts, most votes first, ties by label. The reference
/// supplies comparison evidence and never votes. No approval is implied.
[[nodiscard]] Consensus compare(std::span<const Opinion> passes,
                                std::optional<Opinion> reference = {});

struct Adjudication {
    std::vector<Opinion> originals;
    ReviewEvent decision;
    std::uint64_t selected_pass;
};

[[nodiscard]] Adjudication adjudicate(std::span<const Opinion> passes, ReviewEvent decision,
                                      std::uint64_t selected_pass);

} // namespace didpix::ann
