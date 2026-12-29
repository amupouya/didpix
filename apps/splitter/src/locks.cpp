#include <didpix/apps/splitter/locks.hpp>
#include <algorithm>

namespace didpix::apps::splitter {

Initial locks(std::span<const data::Assignment> members, std::span<const data::Membership> facts,
              const data::Lineage *lineage, data::Rules rules, bool preserve, data::Limits limits) {
    limits.check(members.size());
    limits.emit(members.size());
    for (auto count : {rules.partitions.size(), rules.banned.size(), rules.quotas.size(),
                       rules.support.size()}) {
        limits.check(count);
    }
    size_t used = 0;
    limits.charge(used, members.size(), sizeof(data::Assignment));
    limits.charge(used, rules.partitions.size(), sizeof(data::Id));
    std::vector<data::Id> closed;
    for (auto part : rules.partitions) {
        if (part.closed) {
            closed.push_back(part.id);
        }
    }
    std::ranges::sort(closed);
    std::vector<data::Assignment> rows(members.begin(), members.end());
    for (auto &row : rows) {
        limits.check();
        // Keep a forbidden removal visible in the preview. The data validator
        // reports the conflicting exclusion while the holdout stays intact.
        row.assigned = row.previous;
        if (row.excluded && row.previous && !row.fixed &&
            !std::ranges::binary_search(closed, *row.previous)) {
            row.assigned.reset();
        }
        if (preserve && row.previous && !row.excluded) {
            row.fixed = true;
        }
    }
    std::ranges::sort(rows, {}, &data::Assignment::member);
    limits.bytes -= used;
    data::Split check(rows, facts, lineage, rules, limits);
    return {std::move(rows), std::move(check)};
}
} // namespace didpix::apps::splitter
