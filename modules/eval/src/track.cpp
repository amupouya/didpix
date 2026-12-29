#include <didpix/eval/track.hpp>

#include <unordered_map>
#include <unordered_set>
#include <stdexcept>

namespace didpix::eval {
Tracking track(std::span<const Frame> frames, uint64_t max_gap_ns, std::stop_token stop) {
    struct State {
        Id prediction;
        scene::Time time;
        bool missed;
    };

    std::unordered_map<Id, State> active;
    std::unordered_set<Id> samples, truth, detected;
    Tracking out{};
    out.frames = frames.size();
    long double total = 0;
    std::optional<scene::Time> last;
    for (const auto &frame : frames) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Tracking evaluation cancelled");
        }
        if (frame.cut) {
            active.clear();
            last.reset();
        }
        if ((last && frame.time <= *last) || !samples.insert(frame.sample).second) {
            throw std::invalid_argument("Ambiguous frame order or sample");
        }
        last = frame.time;
        truth.clear();
        detected.clear();
        for (const auto &e : frame.events) {
            if (e.status != Status::hit && e.status != Status::miss && e.status != Status::extra) {
                continue;
            }
            if (e.status != Status::miss) {
                auto p = e.predicted.value().key;
                if (p.sample != frame.sample || !detected.insert(p.object).second) {
                    throw std::invalid_argument("Invalid tracked prediction");
                }
            }
            if (e.status == Status::extra) {
                ++out.counts.fp;
                continue;
            }
            auto key = e.reference.value().key;
            if (key.sample != frame.sample || !truth.insert(key.object).second) {
                throw std::invalid_argument("Invalid reference track");
            }
            auto old = active.find(key.object);
            if (e.status == Status::miss) {
                ++out.counts.fn;
                if (old != active.end()) {
                    old->second.missed = true;
                }
                continue;
            }
            auto id = e.predicted->key.object;
            check_unit(e.quality.value());
            total += *e.quality;
            ++out.counts.tp;
            if (old != active.end() && scene::gap(frame.time, old->second.time) <= max_gap_ns) {
                const auto &previous = old->second;
                if (previous.missed) {
                    ++out.fragments;
                }
                if (id != previous.prediction) {
                    out.switches.push_back({frame.sample, key.object, previous.prediction, id});
                }
            }
            active.insert_or_assign(key.object, State{id, frame.time, false});
        }
    }
    auto c = out.counts;
    out.mota = ratio(static_cast<long double>(c.tp) - c.fp - out.switches.size(),
                     static_cast<long double>(c.tp) + c.fn, Missing::no_references);
    out.mean_similarity = ratio(total, c.tp, Missing::no_matches);
    return out;
}
} // namespace didpix::eval
