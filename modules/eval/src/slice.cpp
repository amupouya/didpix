#include <didpix/eval/slice.hpp>

#include <cmath>
#include <stdexcept>
#include <unordered_map>

namespace didpix::eval {
Slice slice(const Matches &matches, std::span<const Sample> roster, Filter f, const Sizes &sizes,
            std::stop_token stop) {
    if (f.size && (!(f.size->first >= 0 && f.size->first < f.size->second) ||
                   !std::isfinite(f.size->second))) {
        throw std::invalid_argument("Invalid size interval");
    }
    if (matches.protocol.class_agnostic && f.label) {
        throw std::invalid_argument("Class-agnostic matching cannot supply class metrics");
    }
    std::unordered_map<Id, bool> include;
    Slice out{};
    for (auto sample : roster) {
        bool selected =
            (!f.scene || sample.scene == *f.scene) && (!f.source || sample.source == *f.source);
        if (!include.emplace(sample.id, selected).second) {
            throw std::invalid_argument("Repeated sample");
        }
        if (selected) {
            out.samples.push_back(sample.id);
        }
    }
    for (size_t i = 0; i < matches.events.size(); ++i) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Slice cancelled");
        }
        const auto &e = matches.events[i];
        auto key = e.reference ? e.reference->key : e.predicted.value().key;
        if (!include.at(key.sample)) {
            continue;
        }
        if (e.status != Status::hit && e.status != Status::extra && e.status != Status::miss) {
            continue;
        }
        auto label = e.reference ? e.reference->label : e.predicted.value().label;
        if (f.label && label != *f.label) {
            continue;
        }
        if (f.size) {
            double size = (e.reference ? sizes.references : sizes.predictions).at(key);
            if (!(size >= 0 && std::isfinite(size))) {
                throw std::invalid_argument("Invalid object size");
            }
            if (size < f.size->first || size >= f.size->second) {
                continue;
            }
        }
        out.events.push_back(i);
        if (e.status == Status::hit) {
            ++out.counts.tp;
        } else if (e.status == Status::extra) {
            ++out.counts.fp;
        } else {
            ++out.counts.fn;
        }
    }
    return out;
}
} // namespace didpix::eval
