#include <didpix/fmt/ids.hpp>
#include <algorithm>
#include <numeric>
#include <tuple>
#include <utility>

namespace didpix::fmt {
namespace {
template <class Key> void prepare(std::vector<size_t> &index, size_t n, Key key) {
    index.resize(n);
    std::iota(index.begin(), index.end(), size_t{0});
    std::ranges::sort(index, {}, key);
    if (std::ranges::adjacent_find(index, {}, key) != index.end()) {
        throw std::invalid_argument("Duplicate identity");
    }
}
template <class T> void budget(data::Limits limits, size_t n) {
    limits.check(n);
    limits.emit(n);
    size_t used = 0;
    limits.charge(used, n, sizeof(T));
}
void validate(const Identity &row, std::uint64_t max_local, const data::Limits &l, size_t &used) {
    if (row.scope.space.empty() || row.scope.kind > Entity::other ||
        row.external.valueless_by_exception()) {
        throw std::invalid_argument("Incomplete identity");
    }
    if (row.local > max_local) {
        throw std::range_error("Destination ID too large");
    }
    if (row.sample && (row.sample->key.dataset != row.scope.dataset ||
                       (row.scope.kind == Entity::sample && row.sample->key.id != row.local))) {
        throw std::invalid_argument("Mismatched sample key");
    }
    if (row.object && row.scope.kind == Entity::object && row.object->id != row.local) {
        throw std::invalid_argument("Mismatched object key");
    }
    l.charge(used, row.scope.space.size(), 1);
    if (auto key = std::get_if<std::string>(&row.external)) {
        if (key->empty()) {
            throw std::invalid_argument("Missing text identifier");
        }
        l.charge(used, key->size(), 1);
    }
    if (auto key = std::get_if<Anonymous>(&row.external)) {
        if (key->locator.empty()) {
            throw std::invalid_argument("Missing anonymous locator");
        }
        l.charge(used, key->locator.size(), 1);
    }
}
} // namespace

std::optional<data::Alias> Identity::alias() const & noexcept {
    if (auto text = std::get_if<std::string>(&external)) {
        return data::Alias{scope.space, *text};
    }
    return {};
}
Ids::Ids(std::vector<Identity> rows, uint64_t max_local, data::Limits l) : rows_(std::move(rows)) {
    l.check(rows_.size());
    size_t used = 0;
    l.charge(used, rows_.size(), sizeof(Identity) + 2 * sizeof(size_t));
    for (auto &row : rows_) {
        l.check();
        validate(row, max_local, l, used);
    }
    prepare(forward_, rows_.size(),
            [&](size_t i) { return std::tie(rows_[i].scope, rows_[i].external); });
    prepare(reverse_, rows_.size(),
            [&](size_t i) { return std::tie(rows_[i].scope, rows_[i].local); });
    l.check();
}
const Identity *Ids::find(const Scope &scope, const WireId &id) const & {
    auto key = std::tie(scope, id);
    auto get = [&](size_t i) { return std::tie(rows_[i].scope, rows_[i].external); };
    auto it = std::ranges::lower_bound(forward_, key, {}, get);
    return it != forward_.end() && get(*it) == key ? &rows_[*it] : nullptr;
}
const Identity *Ids::reverse(const Scope &scope, uint64_t local) const & {
    auto key = std::tie(scope, std::as_const(local));
    auto get = [&](size_t i) { return std::tie(rows_[i].scope, rows_[i].local); };
    auto it = std::ranges::lower_bound(reverse_, key, {}, get);
    return it != reverse_.end() && get(*it) == key ? &rows_[*it] : nullptr;
}
std::vector<std::optional<uint64_t>> Ids::resolve(const Scope &scope, std::span<const WireId> ids,
                                                  data::Limits l) const {
    budget<std::optional<uint64_t>>(l, ids.size());
    std::vector<std::optional<uint64_t>> out(ids.size());
    for (size_t i = 0; i < ids.size(); ++i) {
        if (!(i % 1024)) {
            l.check();
        }
        if (auto row = find(scope, ids[i])) {
            out[i] = row->local;
        }
    }
    return out;
}
Classes::Classes(std::vector<ann::ClassId> order, uint64_t first, uint64_t last, data::Limits l)
    : order_(std::move(order)), first_(first) {
    l.check(order_.size());
    if (first > last || (!order_.empty() && order_.size() - 1 > last - first)) {
        throw std::range_error("Dense class index overflow");
    }
    size_t used = 0;
    l.charge(used, order_.size(), sizeof(ann::ClassId) + sizeof(size_t));
    prepare(index_, order_.size(), [&](size_t i) { return order_[i]; });
    l.check();
}
std::optional<uint64_t> Classes::encode(ann::ClassId id) const noexcept {
    auto it = std::ranges::lower_bound(index_, id, {}, [&](size_t i) { return order_[i]; });
    if (it == index_.end() || order_[*it] != id) {
        return {};
    }
    return first_ + *it;
}
std::optional<ann::ClassId> Classes::decode(uint64_t index) const noexcept {
    if (index < first_ || index - first_ >= order_.size()) {
        return {};
    }
    return order_[index - first_];
}
ClassPlan::ClassPlan(const ann::Schema &from, const ann::Schema &to,
                     std::span<const ann::ClassMap> links, Classes destination, data::Limits l)
    : destination_(std::move(destination)) {
    l.check(links.size());
    l.check(from.classes().size());
    l.check(to.classes().size());
    for (auto id : destination_.order()) {
        if (!to.find(id)) {
            throw std::invalid_argument("Unknown destination class");
        }
    }
    audit_ = ann::preview(from, to, links, l.output, l.output, l.stop);
    size_t used = 0;
    l.charge(used, audit_.changes.size(), sizeof(ann::ClassChange));
    l.charge(used, audit_.conflicts.size(), sizeof(ann::FieldConflict));
    l.charge(used, audit_.added.size(), sizeof(ann::ClassId));
    std::ranges::sort(audit_.changes, {}, &ann::ClassChange::link);
}
std::vector<ClassBinding> ClassPlan::bind(std::span<const Assignment> rows, data::Limits l) const {
    budget<ClassBinding>(l, rows.size());
    std::vector<ClassBinding> out;
    out.reserve(rows.size());
    for (auto a : rows) {
        if (!(out.size() % 1024)) {
            l.check();
        }
        auto candidates = std::ranges::equal_range(audit_.changes, a.source, {},
                                                   [](const auto &c) { return c.link.source; });
        if (candidates.empty()) {
            throw std::invalid_argument("Unknown source class");
        }
        auto it = candidates.begin();
        if (a.choice) {
            it = std::ranges::lower_bound(candidates, a.choice, {},
                                          [](const auto &c) { return c.link.target; });
            if (it == candidates.end() || it->link.target != a.choice) {
                throw std::invalid_argument("Undeclared class choice");
            }
        } else if (candidates.size() > 1) {
            out.push_back({ann::Mapping::split, {}, {}, false});
            continue;
        }
        auto target = it->link.target;
        out.push_back({it->mapping, target, target ? destination_.encode(*target) : std::nullopt,
                       it->merged});
    }
    return out;
}
} // namespace didpix::fmt
