#include <didpix/apps/splitter/time.hpp>
#include <algorithm>
#include <tuple>

namespace didpix::apps::splitter {

Timeline timeline(const Initial &initial, data::Id gap, data::Limits limits) {
    const auto &units = initial.check.report().units;
    limits.check(initial.rows.size());
    size_t used = 0;
    limits.charge(used, units.size(), sizeof(std::optional<data::Window>) + sizeof(Moment));
    std::vector<std::optional<data::Window>> spans(units.size());
    std::optional<data::Id> clock;
    for (const auto &row : initial.rows) {
        limits.check();
        if (row.excluded) {
            continue;
        }
        if (!row.interval || !row.timebase || (clock && clock != row.timebase)) {
            return {{}, row.member};
        }
        clock = row.timebase;
        const auto leader = initial.check.components().leader(row.member);
        auto it = std::ranges::lower_bound(units, leader, {}, &data::Destination::leader);
        auto &span = spans.at(size_t(it - units.begin()));
        if (!span) {
            span = row.interval;
        } else {
            span->begin = std::min(span->begin, row.interval->begin);
            span->end = std::max(span->end, row.interval->end);
        }
    }
    Timeline result;
    result.moments.reserve(units.size());
    for (size_t i = 0; i < spans.size(); ++i) {
        if (spans[i]) {
            result.moments.push_back({i, 0, *spans[i]});
        }
    }
    limits.emit(result.moments.size());
    std::ranges::sort(result.moments, {}, [](auto m) { return std::tuple(m.span.begin, m.unit); });
    size_t block = 0;
    std::optional<int64_t> end;
    for (auto &m : result.moments) {
        limits.check();
        // Subtract only ordered ticks in unsigned space to cover INT64_MIN
        // through INT64_MAX without signed overflow or adding gap to end.
        if (end && *end <= m.span.begin && uint64_t(m.span.begin) - uint64_t(*end) >= gap) {
            ++block;
        }
        m.block = block;
        if (!end || *end < m.span.end) {
            end = m.span.end;
        }
    }
    return result;
}
} // namespace didpix::apps::splitter
