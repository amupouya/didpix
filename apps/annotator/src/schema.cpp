#include <didpix/apps/annotator/schema.hpp>
#include <algorithm>

namespace didpix::apps::annotator {

Impact impact(const ann::Schema &from, const ann::Schema &to,
              std::span<const ann::ClassMap> mapping, std::span<const Assignment> rows,
              data::Limits limits) {
    limits.check(rows.size());
    Impact result{ann::preview(from, to, mapping, limits.rows, limits.rows, limits.stop), {}, {}};
    auto &m = result.migration;
    std::vector<ann::ClassId> risky;
    for (auto &c : m.conflicts) {
        risky.push_back(c.link.source);
    }
    std::ranges::sort(risky);
    size_t bytes = 0;
    for (auto &row : rows) {
        limits.check();
        auto old = from.find(row.label);
        if (row.version != from.version() || !old) {
            throw std::invalid_argument("Assignment outside pinned schema");
        }
        auto it = std::ranges::lower_bound(m.changes, row.label, {},
                                           [](auto &c) { return c.link.source; });
        if (it == m.changes.end() || it->link.source != row.label) {
            throw std::logic_error("Incomplete schema migration");
        }
        bool remap = it->mapping != ann::Mapping::mapped || it->link.target != row.label;
        if (!remap && !it->merged && !it->renamed && !it->hierarchy && !it->parts &&
            !it->skeleton && m.before == m.after && !std::ranges::binary_search(risky, row.label)) {
            auto next = to.find(row.label);
            if (next->rgb == old->rgb && next->aliases == old->aliases) {
                continue;
            }
        }
        limits.emit(result.affected.size() + 1);
        limits.charge(bytes, remap ? 2 : 1, sizeof(Assignment));
        result.affected.push_back(row);
        if (remap) {
            result.remap.push_back(row);
        }
    }
    return result;
}

} // namespace didpix::apps::annotator
