#include <didpix/apps/benchmark/trace.hpp>
#include <array>
#include <stdexcept>

namespace didpix::apps::benchmark {
void Trace::record(Interval e) {
    if (e.stage < Stage::queue || e.clock < Clock::wall || e.completion < Completion::ready ||
        e.stage > Stage::deliver || e.end < e.begin || e.clock > Clock::device ||
        e.completion > Completion::combined || at(e.stage)) {
        throw std::invalid_argument("Invalid or repeated stage");
    }
    events_.push_back(e);
}

std::optional<Interval> Trace::at(Stage stage) const {
    for (auto e : events_) {
        if (e.stage == stage) {
            return e;
        }
    }
    return {};
}

void Trace::check(Tick elapsed) const {
    for (auto e : events_) {
        if (e.clock == Clock::wall && e.end > elapsed) {
            throw std::invalid_argument("Stage outside batch interval");
        }
    }
}

void validate(const Observation &s, Tick wall) {
    if (!s.count || s.start > wall || s.elapsed > wall - s.start ||
        (!s.receipts.empty() && s.receipts.size() != s.count)) {
        throw std::invalid_argument("Invalid batch measurement");
    }
    for (auto &r : s.receipts) {
        if (r.status < Status::done || r.status > Status::cancelled ||
            (r.status != Status::done && (r.latency || r.late))) {
            throw std::invalid_argument("Invalid delivery receipt");
        }
    }
    s.trace.check(s.elapsed);
}

std::string name(Stage stage) {
    constexpr std::array names{"queue",    "read",   "media_decode", "prepare", "upload", "execute",
                               "download", "decode", "postprocess",  "render",  "deliver"};
    return names.at(static_cast<size_t>(stage));
}
} // namespace didpix::apps::benchmark
