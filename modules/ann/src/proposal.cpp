#include <didpix/ann/proposal.hpp>
#include <algorithm>
#include <stdexcept>
#include <tuple>
#include <utility>

namespace didpix::ann {

Proposal::Proposal(Candidate candidate)
    : candidate_(std::make_shared<const Candidate>(std::move(candidate))) {
    if (!(candidate_->confidence >= 0 && candidate_->confidence <= 1) ||
        candidate_->identity.empty()) {
        throw std::invalid_argument("Invalid candidate evidence");
    }
}

Disposition Proposal::state() const noexcept {
    return history_.empty() ? Disposition::suggested : history_.back().state;
}

Proposal Proposal::decide(const Context &current, Resolution resolution,
                          const Object *result) const {
    if (current != candidate_->context) {
        throw std::invalid_argument("Stale proposal context");
    }
    if ((state() != Disposition::suggested && state() != Disposition::deferred) ||
        resolution.state == Disposition::suggested || resolution.state > Disposition::edited ||
        resolution.state == state() || resolution.result ||
        (!history_.empty() && resolution.time < history_.back().time)) {
        throw std::invalid_argument("Invalid proposal transition");
    }
    const bool accepting =
        resolution.state == Disposition::accepted || resolution.state == Disposition::edited;
    if (accepting != (result != nullptr)) {
        throw std::invalid_argument("Unexpected or missing annotation");
    }
    if (result) {
        if (result->layer != Layer::annotation || result->origin != Origin::human ||
            result->sample != current.sample || result->schema != current.schema ||
            (current.target && (result->key.id != current.target->id ||
                                result->key.version <= current.target->version))) {
            throw std::invalid_argument("Invalid human result");
        }
        resolution.result = result->key;
    }
    Proposal next = *this;
    next.history_.push_back(std::move(resolution));
    return next;
}

namespace {

// Scope rejection history to the originating prediction context so a later run can present
// fresh evidence.
auto identity(const Candidate &candidate) {
    return std::tie(candidate.context, candidate.identity);
}

} // namespace

Rejections::Rejections(std::span<const Proposal> proposals) {
    for (const auto &p : proposals) {
        if (p.state() == Disposition::rejected) {
            rejected_.push_back(p.candidate_);
        }
    }
    std::ranges::sort(rejected_, {}, [](const auto &p) { return identity(*p); });
}

bool Rejections::suppress(const Candidate &candidate) const {
    return std::ranges::binary_search(rejected_, identity(candidate), {},
                                      [](const auto &p) { return identity(*p); });
}

} // namespace didpix::ann
