#include <didpix/apps/evaluator/roster.hpp>

#include <algorithm>

namespace didpix::apps::evaluator {

Roster::Roster(data::Version cohort, eval::Split split, std::vector<Source> sources,
               data::Limits limits)
    : cohort_(cohort), split_(split), sources_(std::move(sources)) {
    if (split < eval::Split::train || split > eval::Split::test) {
        throw std::invalid_argument("Invalid evaluation split");
    }
    limits.check(size());
    limits.emit(size());
    size_t bytes = 0;
    limits.charge(bytes, size(), sizeof(Source) + sizeof(eval::Sample));
    if (!std::ranges::is_sorted(sources_, {}, &Source::ref)) {
        std::ranges::sort(sources_, {}, &Source::ref);
    }
    samples_.reserve(size());
    for (size_t i = 0; i < size(); ++i) {
        limits.check();
        auto &s = sources_[i];
        if (i && s.ref.key == sources_[i - 1].ref.key) {
            throw std::invalid_argument("Repeated source in evaluation cohort");
        }
        samples_.push_back({i, s.scene, s.source});
    }
}

Source Roster::source(eval::Id local) const {
    if (local >= size()) {
        throw std::out_of_range("Unknown local sample");
    }
    return sources_[local];
}

eval::Id Roster::id(data::Ref sample) const {
    auto found = std::ranges::lower_bound(sources_, sample, {}, &Source::ref);
    if (found == sources_.end() || found->ref != sample) {
        throw std::invalid_argument("Unknown or stale evaluation sample");
    }
    return found - sources_.begin();
}

bool Roster::intersects(const Roster &other) const noexcept {
    size_t a = 0, b = 0;
    while (a < size() && b < other.size()) {
        auto left = sources_[a].ref.key, right = other.sources_[b].ref.key;
        if (left == right) {
            return true;
        }
        if (left < right) {
            ++a;
        } else {
            ++b;
        }
    }
    return false;
}

} // namespace didpix::apps::evaluator
