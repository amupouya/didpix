#include <didpix/apps/autolabel/filter.hpp>
#include <stdexcept>
#include <set>

namespace didpix::apps::autolabel {
Selection select(const Profile &profile, std::span<const predict::Region> rows, size_t recorded,
                 const Filter &filter, std::stop_token stop) {
    const auto &s = profile.spec();
    if (s.task != Task::detect || !recorded || !filter.top) {
        throw std::invalid_argument("Invalid detection filter");
    }
    if (rows.size() > s.limits.candidates) {
        throw std::length_error("Candidate limit");
    }
    if (stop.stop_requested()) {
        throw std::runtime_error("Selection cancelled");
    }
    const auto &p = filter.cutoffs;
    bool lost = filter.changed_interpretation || filter.top > recorded ||
                s.retention == Retention::selected;
    if (p.confidence) {
        (void)predict::probability(*p.confidence, predict::Activation::probability);
    }
    for (const auto &c : s.channels) {
        if (!c.label) {
            continue;
        }
        auto it = p.classes.find(*c.label);
        const auto cut = it != p.classes.end() ? it->second : p.confidence.value_or(c.threshold);
        lost = lost || cut < c.threshold;
    }
    if (lost || filter.top != recorded) {
        // retune validates overrides on the ready path. Check them here only
        // when incomplete evidence prevents that call.
        if (!p.classes.empty()) {
            std::set<ann::ClassId> mapped;
            for (const auto &c : s.channels) {
                if (c.label) {
                    mapped.insert(*c.label);
                }
            }
            for (const auto &[label, cut] : p.classes) {
                (void)predict::probability(cut, predict::Activation::probability);
                if (!mapped.contains(label)) {
                    throw std::invalid_argument("Unknown threshold class");
                }
            }
        }
        return {s.retention == Retention::raw ? Recovery::decode : Recovery::rerun};
    }
    return {Recovery::ready, predict::retune(profile.classes(), rows, p, stop)};
}

std::vector<predict::Region> decode(const Profile &profile, predict::Matrix values,
                                    const predict::Head &head, const pipe::Path &path,
                                    uint64_t tile, std::stop_token stop) {
    if (profile.spec().task != Task::detect || profile.spec().retention != Retention::raw) {
        throw std::invalid_argument("Missing raw detector profile");
    }
    return predict::restore(
        path, tile,
        predict::detect(values, head, profile.classes(), profile.spec().limits.candidates, stop),
        stop);
}
} // namespace didpix::apps::autolabel
