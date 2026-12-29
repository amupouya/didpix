#include <didpix/apps/annotator/schema.hpp>
#include <algorithm>

namespace didpix::apps::annotator {
namespace {

bool same_field(const ann::Field &a, const ann::Field &b) {
    return a.id == b.id && a.name == b.name && a.type == b.type && a.required == b.required &&
           a.min_count == b.min_count && a.max_count == b.max_count && a.low == b.low &&
           a.high == b.high && a.allowed == b.allowed;
}

struct Effect {
    ann::ClassId label;
    bool affected, remap;
};

// Compare definitions once per source class. Even a compatible new field
// changes the editor, although it need not create a migration conflict.
Effect effect(const ann::Schema &from, const ann::Schema &to, const ann::ClassChange &change) {
    const auto id = change.link.source;
    if (change.mapping != ann::Mapping::mapped || change.link.target != id) {
        return {id, true, true};
    }
    const auto &a = *from.find(id);
    const auto &b = *to.find(id);
    const bool changed =
        change.merged || change.renamed || change.hierarchy || change.parts || change.skeleton ||
        from.count() != to.count() || a.rgb != b.rgb || a.aliases != b.aliases ||
        !std::ranges::equal(a.attributes.fields(), b.attributes.fields(), same_field);
    return {id, changed, false};
}

} // namespace

Impact impact(const ann::Schema &from, const ann::Schema &to,
              std::span<const ann::ClassMap> mapping, std::span<const Assignment> rows,
              data::Limits limits) {
    limits.check(rows.size());
    Impact result{ann::preview(from, to, mapping, limits.rows, limits.rows, limits.stop), {}, {}};
    std::size_t bytes = 0;
    limits.charge(bytes, from.classes().size(), sizeof(Effect));
    std::vector<Effect> effects;
    effects.reserve(from.classes().size());
    for (const auto &change : result.migration.changes) {
        if (effects.empty() || effects.back().label != change.link.source) {
            effects.push_back(effect(from, to, change));
        }
    }
    for (const auto &row : rows) {
        limits.check();
        auto it = std::ranges::lower_bound(effects, row.label, {}, &Effect::label);
        if (row.version != from.version() || it == effects.end() || it->label != row.label) {
            throw std::invalid_argument("Assignment outside pinned schema");
        }
        if (!it->affected) {
            continue;
        }
        limits.emit(result.affected.size() + 1);
        limits.charge(bytes, it->remap ? 2 : 1, sizeof(Assignment));
        result.affected.push_back(row);
        if (it->remap) {
            result.remap.push_back(row);
        }
    }
    return result;
}
} // namespace didpix::apps::annotator
