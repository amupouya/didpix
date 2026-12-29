#include <didpix/scene/sync.hpp>
#include <didpix/buf/access.hpp>
#include <didpix/buf/size.hpp>
#include <algorithm>
#include <stdexcept>
#include <utility>

namespace didpix::scene {

namespace {

auto lower(const Series &series, std::span<const std::size_t> ids, Time time) {
    return std::ranges::lower_bound(ids, time, {},
                                    [&](std::size_t i) { return series.records()[i].time; });
}

} // namespace

Match match(const Series &series, Query q) {
    if (q.pick > Pick::next) {
        throw std::invalid_argument("Invalid sampling direction");
    }

    // Narrow the search to one segment before comparing timestamps. A nearby sample across a
    // clock discontinuity is ineligible.
    auto ids = series.eligible(q.segment);
    auto it = lower(series, ids, q.time);
    const auto rows = series.records();
    const Record *candidate = nullptr;
    if (it != ids.end() && (q.pick != Pick::previous || rows[*it].time == q.time)) {
        candidate = &rows[*it];
    }
    if (it != ids.begin() && q.pick != Pick::next) {
        const auto &prev = rows[*(it - 1)];
        if (!candidate || gap(prev.time, q.time) <= gap(candidate->time, q.time)) {
            candidate = &prev;
        }
    }
    Match result{series.sensor().id, {}, {}};
    if (candidate) {
        result.distance_ns = gap(candidate->time, q.time);
        if (*result.distance_ns <= q.tolerance_ns) {
            result.record = *candidate;
        }
    }
    return result;
}

std::span<const std::size_t> window(const Series &series, Id segment, Time begin, Time end) {
    if (end < begin) {
        throw std::invalid_argument("Reversed time interval");
    }
    auto ids = series.eligible(segment);
    return {lower(series, ids, begin), lower(series, ids, end)};
}

Rig::Rig(std::vector<Series> sensors) : sensors_(std::move(sensors)) {
    std::vector<Id> ids;
    ids.reserve(sensors_.size());
    for (const auto &series : sensors_) {
        if (series.sensor().scene != sensors_.front().sensor().scene) {
            throw std::invalid_argument("Different scenes");
        }
        ids.push_back(series.sensor().id);
    }
    std::ranges::sort(ids);
    if (std::ranges::adjacent_find(ids) != ids.end()) {
        throw std::invalid_argument("Duplicate sensor");
    }
}

void Rig::sync(std::span<const Query> queries, std::span<Match> out,
               const std::stop_token &stop) const {
    if (out.size() != buf::mul(queries.size(), sensors_.size())) {
        throw std::invalid_argument("Wrong synchronized output size");
    }
    buf::disjoint(queries, out);
    std::size_t i = 0;
    for (const auto &q : queries) {
        for (const auto &series : sensors_) {
            if ((i & 1023u) == 0 && stop.stop_requested()) {
                throw std::runtime_error("Synchronization cancelled");
            }
            out[i++] = match(series, q);
        }
    }
}

} // namespace didpix::scene
