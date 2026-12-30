#include <didpix/apps/evaluator/track.hpp>

#include <numeric>

namespace didpix::apps::evaluator {

namespace {
// Borrow already chronological events. Counting sort is needed only for
// interleaved frames. The caller owns scratch until scoring completes.
void bind_frames(std::span<eval::Frame> frames, std::span<const eval::Event> events,
                 std::span<const Instant> timeline, std::span<const size_t> positions,
                 std::vector<eval::Event> &scratch, const data::Limits &limits) {
    auto position = [&](const eval::Event &e) {
        auto id = e.reference ? e.reference->key.sample : e.predicted->key.sample;
        return positions[id];
    };
    std::vector<size_t> offsets(frames.size() + 1);
    bool sorted = true;
    size_t previous = 0;
    for (const auto &event : events) {
        limits.check();
        auto i = position(event);
        sorted &= i >= previous;
        previous = i;
        ++offsets[i + 1];
    }
    std::partial_sum(offsets.begin(), offsets.end(), offsets.begin());
    if (!sorted) {
        auto cursor = offsets;
        scratch.resize(events.size());
        for (const auto &event : events) {
            limits.check();
            scratch[cursor[position(event)]++] = event;
        }
        events = scratch;
    }
    for (size_t i = 0; i < frames.size(); ++i) {
        frames[i].events = events.subspan(offsets[i], offsets[i + 1] - offsets[i]);
        if (timeline[i].missing && !frames[i].events.empty()) {
            throw std::invalid_argument("Missing view contains events");
        }
    }
}
} // namespace

Tracking track(const Detection &run, std::span<const Instant> timeline, std::uint64_t gap,
               data::Limits limits) {
    auto &roster = run.evidence().roster();
    auto &events = run.matches().events;
    if (timeline.size() != roster.size()) {
        throw std::invalid_argument("Incomplete tracking timeline");
    }
    limits.check(timeline.size());
    limits.check(events.size());
    size_t bytes = 0;
    limits.charge(bytes, timeline.size(), sizeof(eval::Frame) + 3 * sizeof(size_t));
    limits.charge(bytes, events.size(), sizeof(eval::Event));
    limits.charge(bytes, 2, sizeof(size_t));
    std::vector<size_t> positions(roster.size(), roster.size());
    std::vector<eval::Frame> frames;
    frames.reserve(roster.size());
    Tracking result{};
    for (auto &t : timeline) {
        limits.check();
        auto i = roster.id(t.sample);
        auto source = roster.source(i);
        if (source.time && *source.time != t.time) {
            throw std::invalid_argument("Changed frame timestamp");
        }
        if (positions[i] != roster.size()) {
            throw std::invalid_argument("Repeated timeline sample");
        }
        if (!frames.empty() && !t.cut) {
            const auto a = roster.source(frames.back().sample);
            if (a.scene != source.scene || a.source != source.source ||
                a.ref.key.dataset != source.ref.key.dataset) {
                throw std::invalid_argument("Sequence change without cut");
            }
        }
        result.missing += t.missing;
        positions[i] = frames.size();
        frames.push_back({i, t.time, t.cut, {}});
    }
    if (result.missing) {
        // Unmatched ignored references have no match event, so inspect the
        // saved reference list before accepting a missing sensor frame.
        for (auto &r : run.evidence().references()) {
            limits.check();
            if (timeline[positions[r.key.sample]].missing) {
                throw std::invalid_argument("Missing view contains references");
            }
        }
    }
    std::vector<eval::Event> scratch;
    bind_frames(frames, events, timeline, positions, scratch, limits);
    result.score = eval::track(frames, gap, limits.stop);
    limits.emit(result.score.switches.size());
    limits.charge(bytes, result.score.switches.size(), sizeof(data::Ref) + sizeof(eval::Switch));
    result.switch_samples.reserve(result.score.switches.size());
    for (auto &s : result.score.switches) {
        result.switch_samples.push_back(roster.source(s.sample).ref);
    }
    return result;
}

} // namespace didpix::apps::evaluator
