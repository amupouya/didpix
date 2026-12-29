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
    std::vector<data::Assignment> rows(members.begin(), members.end());
    for (auto &row : rows) {
        limits.check();
        row.assigned = row.excluded ? std::nullopt : row.previous;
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
