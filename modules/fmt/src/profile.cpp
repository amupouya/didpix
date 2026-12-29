#include <didpix/fmt/profile.hpp>
#include <algorithm>
#include <map>
#include <set>
#include <stdexcept>
#include <system_error>

namespace didpix::fmt {

namespace {

void check_names(const std::vector<std::string> &names) {
    std::set<std::string_view> unique;
    for (auto &name : names) {
        if (name.empty() || !unique.insert(name).second) {
            throw std::invalid_argument("Invalid profile field or resource");
        }
    }
}

void validate(const Profile &profile) {
    auto &k = profile.key;
    if (k.family.empty() || k.version.empty() || k.dialect.empty() || k.modality.empty() ||
        k.task.empty() || profile.units.empty() || profile.coordinates.empty()) {
        throw std::invalid_argument("Incomplete profile");
    }
    for (auto &op : profile.operations) {
        if (op.status > Status::unsupported ||
            ((op.status == Status::partial || op.status == Status::unsupported) &&
             op.reason.empty()) ||
            ((op.status == Status::verified || op.status == Status::partial) &&
             op.reference.empty())) {
            throw std::invalid_argument("Missing capability evidence");
        }
        check_names(op.fields);
        check_names(op.required);
    }
}

struct Facts {
    bool structural = false, missing = false, conflict = false;
};

void checkpoint(const ProbeLimits &limits) {
    if (limits.stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}

} // namespace

const Support &Profile::describe(Operation op) const & {
    return operations.at(static_cast<size_t>(op));
}

Profiles::Profiles(std::vector<Profile> entries) : entries_(std::move(entries)) {
    for (auto &p : entries_) {
        validate(p);
    }
    std::ranges::sort(entries_, {}, &Profile::key);
    if (std::ranges::adjacent_find(entries_, {}, &Profile::key) != entries_.end()) {
        throw std::invalid_argument("Duplicate profile key");
    }
}

const Profile *Profiles::find(const ProfileKey &key) const & noexcept {
    auto it = std::ranges::lower_bound(entries_, key, {}, &Profile::key);
    return it != entries_.end() && it->key == key ? &*it : nullptr;
}

Match Profiles::match(std::span<const Evidence> facts, bool complete,
                      const std::optional<ProfileKey> &selected, const ProbeLimits &limits) const {
    checkpoint(limits);
    if (facts.size() > limits.observations) {
        throw std::length_error("Probe observation limit");
    }
    Match result{Resolution::unknown, {}, {}};
    if (selected && !find(*selected)) {
        return result;
    }
    // Key by position in the prepared catalogue. This keeps output independent
    // of parser installation and arrival order without copying keys per fact.
    std::map<size_t, Facts> states;
    result.witnesses.reserve(facts.size());
    for (size_t i = 0; i < facts.size(); ++i) {
        if (!(i % 1024)) {
            checkpoint(limits);
        }
        auto &f = facts[i];
        if (selected && f.key != *selected) {
            continue;
        }
        auto p = find(f.key);
        if (!p || f.signal > Signal::contradicts || f.detail.empty()) {
            throw std::invalid_argument("Invalid probe evidence");
        }
        auto pos = static_cast<size_t>(p - entries_.data());
        if (states.size() == limits.candidates && !states.contains(pos)) {
            throw std::length_error("Probe candidate limit");
        }
        auto &s = states[pos];
        s.structural |= f.signal == Signal::structure;
        s.missing |= f.signal == Signal::missing;
        s.conflict |= f.signal == Signal::contradicts;
        result.witnesses.push_back(i);
    }
    size_t confirmed = 0;
    for (auto [index, state] : states) {
        if (state.conflict) {
            continue;
        }
        auto &p = entries_[index];
        bool valid = state.structural && !state.missing;
        result.candidates.push_back({p.key, p.available, valid});
        confirmed += valid;
    }
    if (result.candidates.empty()) {
        if (!states.empty()) {
            result.state = Resolution::conflicting;
        } else if (selected || !complete) {
            result.state = Resolution::insufficient;
        }
    } else if (!complete || !confirmed) {
        result.state = Resolution::insufficient;
    } else if (result.candidates.size() > 1) {
        result.state = Resolution::ambiguous;
    } else {
        result.state = Resolution::unique;
    }
    checkpoint(limits);
    return result;
}

} // namespace didpix::fmt
