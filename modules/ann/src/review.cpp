#include <didpix/ann/review.hpp>
#include <algorithm>
#include <stdexcept>
#include <utility>

namespace didpix::ann {

namespace {

void check(const ReviewEvent &e) {
    if (e.role > Role::adjudicator || e.verdict > Verdict::adjudicate || e.reason.empty() ||
        (e.verdict == Verdict::adjudicate && (e.role != Role::adjudicator || !e.evidence))) {
        throw std::invalid_argument("Invalid review event");
    }
}

} // namespace

void Review::record(ReviewEvent e) {
    check(e);
    if (e.target != target_ || (!events_.empty() && e.time < events_.back().time)) {
        throw std::invalid_argument("Stale review event");
    }
    auto next = stage_;
    if (e.verdict == Verdict::submit) {
        if (stage_ != Stage::draft) {
            throw std::invalid_argument("Only drafts can be submitted");
        }
        next = Stage::submitted;
    } else if (e.verdict == Verdict::approve || e.verdict == Verdict::return_issue) {
        if (stage_ != Stage::submitted || e.role == Role::annotator) {
            throw std::invalid_argument("Expected review of a submitted object");
        }
        next = e.verdict == Verdict::approve ? Stage::approved : Stage::returned;
    }
    events_.push_back(std::move(e));
    stage_ = next;
}

void Review::revise(ObjectKey next) {
    if (target_.id != next.id || target_.version >= next.version) {
        throw std::invalid_argument("Invalid revision");
    }
    target_ = next;
    stage_ = Stage::draft;
}

Consensus compare(std::span<const Opinion> passes, std::optional<Opinion> reference) {
    if (passes.empty() || (reference && reference->target != passes.front().target)) {
        throw std::invalid_argument("Missing passes or stale reference");
    }
    std::vector<std::uint64_t> ids;
    std::vector<std::optional<std::uint64_t>> labels;
    ids.reserve(passes.size());
    labels.reserve(passes.size());
    for (const auto &p : passes) {
        if (p.target != passes.front().target) {
            throw std::invalid_argument("Mismatched review targets");
        }
        ids.push_back(p.pass);
        labels.push_back(p.label);
    }

    // Each pass contributes at most one vote. Check pass identities before tallying labels.
    std::ranges::sort(ids);
    if (std::ranges::adjacent_find(ids) != ids.end()) {
        throw std::invalid_argument("Duplicate pass");
    }
    std::ranges::sort(labels);
    Consensus out{};
    for (auto label : labels) {
        if (out.votes.empty() || out.votes.back().label != label) {
            out.votes.push_back({label, 1});
        } else {
            ++out.votes.back().count;
        }
    }
    std::ranges::sort(out.votes, [](const Vote &a, const Vote &b) {
        return a.count != b.count ? a.count > b.count : a.label < b.label;
    });
    out.conflict = out.votes.size() > 1;
    out.tied = out.conflict && out.votes[0].count == out.votes[1].count;
    if (reference && !out.tied) {
        out.agrees_with_reference = out.votes.front().label == reference->label;
    }
    return out;
}

Adjudication adjudicate(std::span<const Opinion> passes, ReviewEvent decision,
                        std::uint64_t selected_pass) {
    check(decision);
    (void)compare(passes);
    if (decision.verdict != Verdict::adjudicate || decision.target != passes.front().target ||
        std::ranges::find(passes, selected_pass, &Opinion::pass) == passes.end()) {
        throw std::invalid_argument("Invalid adjudication");
    }
    return {{passes.begin(), passes.end()}, std::move(decision), selected_pass};
}

} // namespace didpix::ann
