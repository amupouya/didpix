#include "custom.hpp"
#include <algorithm>
#include <cmath>

namespace didpix::fmt::custom {

using namespace detail;

namespace {

// The schema chooses the coordinate order. Four numbers alone cannot distinguish corners from a
// center and size.
geo::XYXY rectangle(const Numbers &v, Order order) {
    if (v.size() != 4) {
        throw Invalid("rectangle length");
    }
    geo::XYXY out;
    switch (order) {
    case Order::xyxy:
        out = {v[0], v[1], v[2], v[3]};
        break;
    case Order::xywh:
        out = geo::convert<geo::XYXY>(geo::XYWH{v[0], v[1], v[2], v[3]});
        break;
    case Order::cxcywh:
        out = geo::convert<geo::XYXY>(geo::CXCYWH{v[0], v[1], v[2], v[3]});
        break;
    default:
        throw Invalid("box order");
    }
    if (geo::validate(out).issue != geo::BoxIssue::none) {
        throw Invalid("rectangle");
    }
    return out;
}

using Key = std::variant<int64_t, uint64_t, Text>;

Key identity(const Cell &c, const Field &f) {
    if (c.index() != size_t(f.type) + 1) {
        throw Invalid(f.name);
    }
    if (auto p = std::get_if<int64_t>(&c)) {
        return *p;
    }
    if (auto p = std::get_if<uint64_t>(&c)) {
        return *p;
    }
    if (auto p = std::get_if<std::string>(&c); p && !p->empty()) {
        return Text(*p);
    }
    throw Invalid(f.name);
}

} // namespace

void detail::validate(const Row &row, const Program &p, size_t index, const Limits &limits) {
    poll(limits);
    limit(row.cells.size() > limits.columns ||
          row.extra.size() > limits.columns - row.cells.size() ||
          row.original.size() > limits.document);
    if (row.cells.size() != p.spec.fields.size() ||
        (tabular(p.spec.format) ? !row.original.empty() : !row.extra.empty()) ||
        (!p.spec.retain && (!row.original.empty() || !row.extra.empty()))) {
        throw Invalid("row layout", index);
    }
    size_t values = 0;
    for (size_t i = 0; i < row.cells.size(); ++i) {
        auto &f = p.spec.fields[i];
        auto &c = row.cells[i];
        if (auto presence = std::get_if<Presence>(&c)) {
            if (*presence < Presence::absent || *presence > Presence::null || f.required) {
                throw Invalid(f.name, index);
            }
            continue;
        }
        if (c.index() != size_t(f.type) + 1) {
            throw Invalid(f.name, index);
        }
        auto text = [&](Text v) {
            limit(v.size() > limits.field);
            if (f.role == Role::label && !p.labels.empty() && !p.labels.contains(v)) {
                throw Invalid(f.name, index);
            }
        };
        if (auto s = std::get_if<std::string>(&c)) {
            text(*s);
            if (!f.space.empty() && s->empty()) {
                throw Invalid(f.name, index);
            }
        }
        if (auto labels = std::get_if<Strings>(&c)) {
            limit(labels->size() > limits.values - values);
            values += labels->size();
            for (auto &label : *labels) {
                text(label);
            }
        }
        if (auto real = std::get_if<double>(&c); real && !std::isfinite(*real)) {
            throw Invalid(f.name, index);
        }
        if (auto v = std::get_if<Numbers>(&c)) {
            limit(v->size() > limits.values - values);
            values += v->size();
            if (std::ranges::any_of(*v, [](auto x) { return !std::isfinite(x); })) {
                throw Invalid(f.name, index);
            }
            if (f.order == Order::xy || f.order == Order::xyz) {
                if (v->empty() || v->size() % (f.order == Order::xy ? 2 : 3)) {
                    throw Invalid(f.name, index);
                }
            } else if (f.order != Order::none) {
                (void)rectangle(*v, f.order);
            }
        }
    }
}

geo::XYXY box(const Row &row, const Mapping &mapping, Text name) {
    auto i = mapping.index(name);
    if (i >= row.cells.size() || !std::holds_alternative<Numbers>(row.cells[i])) {
        throw Invalid("box field");
    }
    return rectangle(std::get<Numbers>(row.cells[i]), mapping.spec().fields[i].order);
}

std::vector<std::vector<size_t>> groups(std::span<const Row> rows, const Mapping &mapping,
                                        const Limits &limits) {
    poll(limits);
    limit(rows.size() > limits.rows);
    auto &p = Program::get(mapping);
    if (p.groups.empty()) {
        throw Invalid("no group keys");
    }
    std::map<std::vector<Key>, size_t> index;
    std::vector<std::vector<size_t>> out;
    std::vector<Key> key;
    for (size_t i = 0; i < rows.size(); ++i) {
        poll(limits);
        key.clear();
        for (auto j : p.groups) {
            key.push_back(identity(rows[i].cells.at(j), p.spec.fields[j]));
        }
        auto [it, ok] = index.try_emplace(key, out.size());
        if (ok) {
            out.emplace_back();
        }
        out[it->second].push_back(i);
    }
    return out;
}

std::vector<std::optional<size_t>> join(std::span<const Row> left, const Mapping &from,
                                        Text foreign, std::span<const Row> right, const Mapping &to,
                                        Text primary, const Limits &limits) {
    poll(limits);
    limit(left.size() > limits.rows || right.size() > limits.rows);
    auto a = from.index(foreign), b = to.index(primary);
    auto &fa = from.spec().fields[a];
    auto &fb = to.spec().fields[b];
    if (fa.type != fb.type || fa.space.empty() || fa.space != fb.space) {
        throw Invalid("join scope");
    }
    std::map<Key, size_t> index;
    for (size_t i = 0; i < right.size(); ++i) {
        poll(limits);
        if (!index.emplace(identity(right[i].cells.at(b), fb), i).second) {
            throw Invalid("duplicate provider", i);
        }
    }
    std::vector<std::optional<size_t>> out(left.size());
    for (size_t i = 0; i < left.size(); ++i) {
        poll(limits);
        auto &cell = left[i].cells.at(a);
        if (std::holds_alternative<Presence>(cell)) {
            continue;
        }
        if (auto it = index.find(identity(cell, fa)); it != index.end()) {
            out[i] = it->second;
        }
    }
    return out;
}

} // namespace didpix::fmt::custom
