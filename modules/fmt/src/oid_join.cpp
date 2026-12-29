#include <didpix/fmt/oid.hpp>
#include <map>
#include <tuple>
#include <system_error>

namespace didpix::fmt::oid {

namespace {

using BoxKey = std::tuple<Text, Text, double, double, double, double>;

BoxKey key(Text image, Text label, geo::XYXY rect) {
    return {image, label, rect.x1, rect.y1, rect.x2, rect.y2};
}

template <class K>
struct Index {
    std::map<K, Link> entries;

    void add(const K &k, Position p) {
        auto [it, ok] = entries.try_emplace(k, Link{Match::unique, p});
        if (!ok) {
            it->second = {Match::ambiguous};
        }
    }

    Link lookup(const K &k) const {
        auto it = entries.find(k);
        return it == entries.end() ? Link{Match::missing} : it->second;
    }
};

void poll(const Limits &limits) {
    if (limits.stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}

} // namespace

std::vector<Links> join(std::span<const Table> tables, const Layout *files, const Limits &limits) {
    poll(limits);
    size_t count = 0;
    bool need_boxes = false;
    for (auto &t : tables) {
        if (t.rows.size() > limits.rows - count || t.columns.size() > limits.columns) {
            throw std::length_error("Open Images join limit");
        }
        count += t.rows.size();
        need_boxes |= t.kind == Kind::masks || t.kind == Kind::relations;
    }
    Index<Text> images, categories;
    Index<BoxKey> boxes;
    std::vector<Links> out(count);
    // First index provider tables only. A second pass over consumers resolves
    // shuffled tables without retaining a second copy of their text fields.
    for (int pass = 0; pass < 2; ++pass) {
        size_t base = 0;
        for (size_t i = 0; i < tables.size(); ++i) {
            auto &t = tables[i];
            bool catalog = t.kind == Kind::images || t.kind == Kind::classes;
            bool process = pass ? !catalog : catalog || (need_boxes && t.kind == Kind::boxes);
            if (process) {
                Columns columns(t.kind, t.columns);
                for (size_t j = 0; j < t.rows.size(); ++j) {
                    poll(limits);
                    auto &r = out[base + j];
                    r.source = {i, j};
                    auto fact = columns.parse(t.rows[j], j);
                    std::visit(
                        [&](auto &value) {
                            using T = std::decay_t<decltype(value)>;
                            if constexpr (std::is_same_v<T, Image>) {
                                images.add(value.id, r.source);
                            } else if constexpr (std::is_same_v<T, Category>) {
                                categories.add(value.id, r.source);
                            } else {
                                if constexpr (std::is_same_v<T, Box>) {
                                    if (!pass) {
                                        boxes.add(key(value.image, value.label, value.rect),
                                                  r.source);
                                        return;
                                    }
                                }
                                r.image = images.lookup(value.image);
                                if constexpr (std::is_same_v<T, Relation>) {
                                    r.label = categories.lookup(value.first);
                                    r.second = categories.lookup(value.second);
                                    r.first_box =
                                        boxes.lookup(key(value.image, value.first, value.a));
                                    if (value.predicate != "is") {
                                        r.second_box =
                                            boxes.lookup(key(value.image, value.second, value.b));
                                    }
                                } else {
                                    r.label = categories.lookup(value.label);
                                }
                                if constexpr (std::is_same_v<T, Mask>) {
                                    r.first_box =
                                        boxes.lookup(key(value.image, value.label, value.start));
                                    r.file = Match::missing;
                                    if (files) {
                                        auto hits = files->find(value.path);
                                        if (hits.size() > 1) {
                                            r.file = Match::ambiguous;
                                        } else if (!hits.empty()) {
                                            auto &e = files->entries()[hits.front()];
                                            if (e.state == State::present && e.size) {
                                                r.file = Match::unique;
                                                r.mask = e.key;
                                            }
                                        }
                                    }
                                }
                            }
                        },
                        fact);
                }
            }
            base += t.rows.size();
        }
    }
    return out;
}

} // namespace didpix::fmt::oid
