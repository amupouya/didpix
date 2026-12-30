#include <didpix/data/select.hpp>
#include <algorithm>
#include <cmath>
#include <numeric>

namespace didpix::data {

namespace {

void require(bool ok) {
    if (!ok) {
        throw std::invalid_argument("Invalid selection scope or predicate");
    }
}

std::size_t storage(std::size_t n, std::size_t width, Limits limits) {
    limits.check(n);
    std::size_t bytes = 0;
    limits.charge(bytes, n, width);
    return bytes;
}

} // namespace

Selection::Selection(Version v, Level level, std::span<const Subject> items, Limits l)
    : version_(v), level_(level) {
    storage(items.size(), 2 * sizeof(Subject) + sizeof(std::size_t), l);
    require(level <= Level::observation);
    std::vector<std::size_t> order;
    order.reserve(items.size());
    for (auto &x : items) {
        l.check();
        require(x.sample.key.dataset == v.id && x.object.has_value() == (level == Level::object) &&
                x.role.has_value() == (level == Level::observation));
        order.push_back(order.size());
    }
    auto key = [&](auto i) { return std::tuple(items[i], i); };
    if (!std::ranges::is_sorted(order, {}, key)) {
        std::ranges::sort(order, {}, key);
    }
    std::vector<bool> skip(items.size());
    for (std::size_t i = 1; i < order.size(); ++i) {
        if (items[order[i]] == items[order[i - 1]]) {
            skip[order[i]] = true;
        }
    }
    for (std::size_t i = 0; i < items.size(); ++i) {
        if (!skip[i]) {
            l.emit(items_.size() + 1);
            items_.push_back(items[i]);
        }
    }
}

Selection Selection::combine(const Selection &b, SetOp op, Limits l) const {
    require(version_ == b.version_ && level_ == b.level_ && op <= SetOp::subtract);
    auto bytes = storage(items_.size(), sizeof(Subject) * 3, l);
    l.charge(bytes, b.items_.size(), sizeof(Subject) * 3);
    if (std::ranges::is_sorted(items_) && std::ranges::is_sorted(b.items_)) {
        // Keep left order even for a union whose right-only keys precede the left keys.
        Selection out(version_, level_, {}, l);
        auto append = [&](Subject key) {
            l.emit(out.items_.size() + 1);
            out.items_.push_back(key);
        };
        auto right = b.items_.begin();
        if (op == SetOp::unite) {
            for (auto &x : items_) {
                append(x);
            }
            auto left = items_.begin();
            for (auto &y : b.items_) {
                l.check();
                while (left != items_.end() && *left < y) {
                    ++left;
                }
                if (left == items_.end() || *left != y) {
                    append(y);
                }
            }
        } else {
            for (auto &x : items_) {
                l.check();
                while (right != b.items_.end() && *right < x) {
                    ++right;
                }
                if ((right != b.items_.end() && *right == x) == (op == SetOp::intersect)) {
                    append(x);
                }
            }
        }
        return out;
    }
    if (op == SetOp::unite) {
        auto joined = items_;
        joined.insert(joined.end(), b.items_.begin(), b.items_.end());
        return Selection(version_, level_, joined, l);
    }
    auto index = b.items_;
    std::ranges::sort(index);
    // Filtering the already unique left side cannot introduce duplicates.
    Selection result(version_, level_, {}, l);
    for (auto &s : items_) {
        l.check();
        if (std::ranges::binary_search(index, s) == (op == SetOp::intersect)) {
            l.emit(result.items_.size() + 1);
            result.items_.push_back(s);
        }
    }
    return result;
}

Selection Selection::samples(Limits l) const {
    storage(items_.size(), sizeof(Subject) * 4, l);
    auto v = items_;
    for (auto &s : v) {
        s.object.reset();
        s.role.reset();
    }
    return Selection(version_, Level::sample, v, l);
}

Selection Selection::complement(const Snapshot &s, Limits l) const {
    require(s.version() == version_ && s.manifest().complete && level_ == Level::sample);
    require(items_.size() <= s.size());
    const auto count = s.size() - items_.size();
    auto bytes = storage(count, sizeof(Subject), l);
    l.check(s.size());
    l.emit(count);
    std::vector<Ref> ordered;
    if (!std::ranges::is_sorted(items_, {}, &Subject::sample)) {
        l.charge(bytes, items_.size(), sizeof(Ref));
        ordered.reserve(items_.size());
        for (auto &item : items_) {
            ordered.push_back(item.sample);
        }
        std::ranges::sort(ordered);
    }
    // Merge the snapshot blocks directly. Every selected reference must
    // be consumed once, with its exact revision, even across block edges.
    Selection out(version_, level_, {}, l);
    out.items_.reserve(count);
    size_t i = 0;
    for (size_t block = 0; block < s.blocks(); ++block) {
        for (auto &row : s.block(block).rows()) {
            l.check();
            if (i < items_.size()) {
                const auto &next = ordered.empty() ? items_[i].sample : ordered[i];
                require(row.ref.key <= next.key);
                if (row.ref.key == next.key) {
                    require(row.ref == next);
                    ++i;
                    continue;
                }
            }
            require(out.items_.size() < count);
            out.items_.push_back({row.ref});
        }
    }
    require(i == items_.size());
    return out;
}

Selection Selection::ranked(const Column &c, bool desc, Limits l) const {
    c.validate(version_, l);
    storage(items_.size(), sizeof(std::pair<Value, Subject>) + sizeof(Subject), l);
    l.emit(items_.size());
    std::vector<std::pair<Value, Subject>> pairs;
    pairs.reserve(items_.size());
    for (auto x : items_) {
        l.check();
        pairs.emplace_back(c.lookup(x), x);
    }
    std::ranges::sort(pairs, [&](auto &a, auto &b) {
        if (a.first == b.first) {
            return a.second < b.second;
        }
        if (!a.first.index() || !b.first.index()) {
            return a.first.index() != 0;
        }
        return desc ? a.first > b.first : a.first < b.first;
    });
    // Ranking only permutes valid subjects. Preserve the rank directly.
    Selection out(version_, level_, {}, l);
    out.items_.reserve(items_.size());
    for (auto &p : pairs) {
        l.check();
        out.items_.push_back(p.second);
    }
    return out;
}

std::vector<Resolved> Selection::resolve(const Snapshot &s, Limits l) const {
    require(s.version().id == version_.id);
    auto bytes = storage(items_.size(), sizeof(Resolved), l);
    l.emit(items_.size());
    std::vector<Resolved> out(items_.size());
    std::vector<std::size_t> order;
    const auto key = [](const Subject &x) { return x.sample.key; };
    if (level_ == Level::object && !std::ranges::is_sorted(items_, {}, key)) {
        l.charge(bytes, items_.size(), sizeof(size_t));
        order.resize(items_.size());
        std::iota(order.begin(), order.end(), size_t{0});
        std::ranges::sort(order, {}, [&](auto i) { return key(items_[i]); });
    }
    std::vector<Focus> objects;
    const Sample *previous = nullptr;
    auto identity = [](Focus f) { return std::pair(f.document, f.object.id); };
    const Sample *row = nullptr;
    std::optional<Key> last;
    for (size_t j = 0; j < items_.size(); ++j) {
        l.check();
        const auto i = order.empty() ? j : order[j];
        const auto &x = items_[i];
        if (last != x.sample.key) {
            last = x.sample.key;
            row = s.find(*last);
        }
        if (!row || row->quarantined) {
            out[i] = {x,
                      (!row && s.manifest().complete) ? Resolution::removed
                                                      : Resolution::unavailable,
                      {}};
            continue;
        }
        auto now = x;
        now.sample = row->ref;
        if (x.object) {
            if (row != previous) {
                previous = row;
                objects.clear();
                if (objects.capacity() < row->labels.size()) {
                    l.charge(bytes, row->labels.size() - objects.capacity(), sizeof(Focus));
                    objects.reserve(row->labels.size());
                }
                for (auto &label : row->labels) {
                    objects.push_back(label.focus);
                }
                std::ranges::sort(objects);
                objects.erase(std::ranges::unique(objects).begin(), objects.end());
            }
            auto matches = std::ranges::equal_range(objects, identity(*x.object), {}, identity);
            if (matches.size() != 1) {
                out[i] = {x,
                          !matches.empty() ? Resolution::ambiguous
                                           : (row->labels_complete ? Resolution::removed
                                                                   : Resolution::unavailable),
                          {}};
                continue;
            }
            now.object = matches.front();
        }
        if (x.role) {
            auto slot = row->role(*x.role);
            if (!slot || slot->state != Availability::available) {
                out[i] = {x, Resolution::unavailable, {}};
                continue;
            }
        }
        // A new sample revision can retain an unchanged object in the same document.
        bool unchanged = x.object ? x.object == now.object : x == now;
        out[i] = {x, unchanged ? Resolution::unchanged : Resolution::changed, now};
    }
    return out;
}

struct Postings::Index {
    Version version;
    Level level;
    std::size_t type, missing = 0;
    bool complete;
    std::vector<char> text;
    std::vector<Cell> entries;
};

Postings::Postings(const Column &column, Level level, Limits l) {
    column.validate(column.snapshot, l);
    auto idx = std::make_shared<Index>();
    idx->version = column.snapshot;
    idx->level = level;
    idx->type = column.type;
    idx->complete = column.complete;
    std::size_t used = 0, text = 0;
    for (auto &cell : column.cells) {
        require(cell.subject.object.has_value() == (level == Level::object) &&
                cell.subject.role.has_value() == (level == Level::observation));
        if (!cell.value.index()) {
            ++idx->missing;
            continue;
        }
        if (auto v = std::get_if<std::string_view>(&cell.value)) {
            l.charge(text, v->size(), 1);
        }
    }
    l.charge(used, text, 1);
    l.charge(used, column.cells.size() - idx->missing, sizeof(Cell));
    idx->text.reserve(text);
    idx->entries.reserve(column.cells.size() - idx->missing);
    for (auto cell : column.cells) {
        l.check();
        if (!cell.value.index()) {
            continue;
        }
        if (auto v = std::get_if<std::string_view>(&cell.value)) {
            auto start = idx->text.size();
            if (!v->empty()) {
                idx->text.insert(idx->text.end(), v->begin(), v->end());
                *v = std::string_view(idx->text.data() + start, v->size());
            } else {
                *v = {};
            }
        }
        idx->entries.push_back(cell);
    }
    std::ranges::sort(idx->entries, {}, [](auto &c) { return std::pair(c.value, c.subject); });
    l.check();
    index_ = std::move(idx);
}

bool Postings::complete() const {
    return index_->complete;
}

std::size_t Postings::missing() const {
    return index_->missing;
}

Selection Postings::equal(Value x, Limits l) const {
    return query(x, {}, l);
}

Selection Postings::range(Value x, Value y, Limits l) const {
    return query(x, y, l);
}

Selection Postings::query(Value x, std::optional<Value> y, Limits l) const {
    require(x.index() == index_->type && (!y || (y->index() == x.index() && x < *y)));
    if (auto v = std::get_if<double>(&x)) {
        require(std::isfinite(*v) && (!y || std::isfinite(std::get<double>(*y))));
    }
    auto &rows = index_->entries;
    auto first = std::ranges::lower_bound(rows, x, {}, &Cell::value);
    auto last = y ? std::ranges::lower_bound(rows, *y, {}, &Cell::value)
                  : std::ranges::upper_bound(rows, x, {}, &Cell::value);
    auto n = static_cast<std::size_t>(last - first);
    storage(n, sizeof(Subject) * 4, l);
    l.emit(n);
    std::vector<Subject> items;
    items.reserve(n);
    for (; first != last; ++first) {
        l.check();
        items.push_back(first->subject);
    }
    return Selection(index_->version, index_->level, items, l);
}

namespace {

enum class Truth { no, unknown, yes };

Truth truth(bool x) {
    return x ? Truth::yes : Truth::no;
}

Value literal(const Literal &x) {
    if (auto p = std::get_if<std::string>(&x)) {
        return std::string_view(*p);
    }
    return std::visit(
        [](auto &v) -> Value {
            if constexpr (std::is_same_v<std::decay_t<decltype(v)>, std::string>) {
                return {};
            } else {
                return v;
            }
        },
        x);
}

Truth compare(Value x, const Term &t) {
    if (t.op == Op::exists) {
        return truth(x.index() != 0);
    }
    if (!x.index()) {
        return Truth::unknown;
    }
    require(x.index() == t.args.front().index());
    if (t.op == Op::range) {
        return truth(x >= literal(t.args[0]) && x < literal(t.args[1]));
    }
    return truth(std::ranges::any_of(t.args, [&](auto &arg) { return x == literal(arg); }));
}

Truth test_labels(const Sample &sample, const Term &t) {
    for (auto &a : sample.labels) {
        auto value =
            t.field == Field::label ? a.label : Id(sample.document(a.focus.document)->layer);
        if (compare(value, t) == Truth::yes) {
            return Truth::yes;
        }
    }
    return sample.labels_complete ? Truth::no : Truth::unknown;
}

// Absence of examination data cannot prove that the requested state is false.
Truth test_coverage(const Sample &sample, const Term &t, std::optional<Focus> focus) {
    bool seen = false;
    for (auto &a : sample.coverage) {
        if (focus && a.document != focus->document) {
            continue;
        }
        seen = true;
        if (compare(t.field == Field::file ? Id(a.file) : Id(a.state), t) == Truth::yes) {
            return Truth::yes;
        }
    }
    return seen ? Truth::no : Truth::unknown;
}

Truth test(const Sample &sample, const Term &t, std::optional<Focus> focus, const Column *column,
           std::size_t count) {
    auto slot = t.field >= Field::width && t.field <= Field::time ? sample.role(t.role) : nullptr;
    Value v;
    switch (t.field) {
    case Field::id:
        v = sample.ref.key.id;
        break;
    case Field::locator:
        v = sample.locator;
        break;
    case Field::synthetic:
        v = sample.synthetic;
        break;
    case Field::quarantined:
        v = sample.quarantined;
        break;
    case Field::width:
        if (slot && slot->extent) {
            v = slot->extent->width;
        }
        break;
    case Field::height:
        if (slot && slot->extent) {
            v = slot->extent->height;
        }
        break;
    case Field::aspect:
        if (slot && slot->extent) {
            v = double(slot->extent->width) / slot->extent->height;
        }
        break;
    case Field::sensor:
        if (slot && slot->source) {
            v = slot->source->sensor;
        }
        break;
    case Field::modality:
        if (slot) {
            v = Id(slot->modality);
        }
        break;
    case Field::time:
        if (slot && slot->time) {
            v = *slot->time;
        }
        break;
    case Field::count:
        if (sample.labels_complete) {
            v = Id(count);
        }
        break;
    case Field::label:
    case Field::layer:
        return test_labels(sample, t);
    case Field::file:
    case Field::examination:
        return test_coverage(sample, t, focus);
    case Field::projected:
        v = column->lookup({sample.ref, focus});
        break;
    }
    return compare(v, t);
}

// Reuse one stack and label workspace across the page. Copy labels only for
// rows whose input order prevents grouping adjacent entries by object.
struct Evaluation {
    std::span<const Term> terms;
    std::vector<const Column *> projected;
    std::vector<Truth> stack;
    std::vector<Label> ordered;
    bool needs_count = false;
    size_t count = 0;

    Evaluation(std::span<const Term> expression, std::span<const Column> columns,
               const Limits &limits, size_t &bytes)
        : terms(expression) {
        stack.reserve(terms.size());
        for (const auto &term : terms) {
            if (term.op >= Op::both) {
                continue;
            }
            needs_count |= term.field == Field::count;
            if (term.field != Field::projected) {
                continue;
            }
            const Column *bound = nullptr;
            for (const auto &column : columns) {
                if (column.field == term.column) {
                    require(!bound);
                    bound = &column;
                }
            }
            require(bound != nullptr);
            limits.charge(bytes, 1, sizeof(bound));
            projected.push_back(bound);
        }
    }

    void group_objects(Sample &r, const Limits &l, std::size_t &bytes) {
        if (!std::ranges::is_sorted(r.labels, {}, &Label::focus)) {
            if (ordered.capacity() < r.labels.size()) {
                l.charge(bytes, r.labels.size() - ordered.capacity(), sizeof(Label));
                ordered.reserve(r.labels.size());
            }
            ordered.assign(r.labels.begin(), r.labels.end());
            std::ranges::sort(ordered, {}, &Label::focus);
            r.labels = ordered;
        }
        if (needs_count) {
            count = 0;
            const Focus *previous = nullptr;
            for (const auto &label : r.labels) {
                count += !previous || *previous != label.focus;
                previous = &label.focus;
            }
        }
    }

    Truth evaluate(const Sample &r, std::optional<Focus> x) {
        // Truth values are ordered no < unknown < yes. Min and max therefore
        // implement conjunction and disjunction without losing unknowns.
        stack.clear();
        auto column = projected.begin();
        for (auto &t : terms) {
            if (t.op == Op::negate) {
                stack.back() = Truth(2 - int(stack.back()));
            } else if (t.op == Op::both || t.op == Op::either) {
                auto b = stack.back();
                stack.pop_back();
                stack.back() =
                    t.op == Op::both ? std::min(stack.back(), b) : std::max(stack.back(), b);
            } else {
                const auto *bound = t.field == Field::projected ? *column++ : nullptr;
                stack.push_back(test(r, t, x, bound, count));
            }
        }
        return stack.back();
    }

    Truth match(Sample &r, Match mode, const Limits &l) {
        if (mode == Match::sample) {
            return evaluate(r, {});
        }
        const bool any = mode == Match::any_object;
        auto result = r.labels_complete ? truth(!any) : Truth::unknown;
        // Each predicate sees only the current object's labels. The
        // sample is a page-local view and the snapshot remains untouched.
        auto remaining = r.labels;
        while (!remaining.empty()) {
            l.check();
            const auto focus = remaining.front().focus;
            size_t end = 1;
            while (end < remaining.size() && remaining[end].focus == focus) {
                ++end;
            }
            r.labels = remaining.first(end);
            remaining = remaining.subspan(end);
            auto value = evaluate(r, focus);
            result = any ? std::max(result, value) : std::min(result, value);
            if (result == truth(any)) {
                break;
            }
        }
        return result;
    }
};

} // namespace

Filter::Filter(Version q, Match m, std::vector<Term> terms)
    : query_(q), match_(m), terms_(std::move(terms)) {
    require(m <= Match::all_objects);
    std::size_t depth = 0;
    for (auto &t : terms_) {
        require(t.op <= Op::negate && t.field <= Field::projected);
        if (t.op >= Op::both) {
            require(t.args.empty() && depth >= (t.op == Op::negate ? 1u : 2u));
            if (t.op != Op::negate) {
                --depth;
            }
            continue;
        }
        ++depth;
        require(t.op == Op::member ? !t.args.empty()
                                   : t.args.size() == (t.op == Op::range    ? 2u
                                                       : t.op == Op::exists ? 0u
                                                                            : 1u));
        for (auto &a : t.args) {
            require(a.index() != 0 && a.index() == t.args[0].index() &&
                    (!std::holds_alternative<double>(a) || std::isfinite(std::get<double>(a))));
        }
        if (!t.args.empty() && t.field != Field::projected) {
            auto type = t.field == Field::locator                                        ? 5u
                        : t.field == Field::aspect                                       ? 4u
                        : t.field == Field::time                                         ? 3u
                        : (t.field == Field::synthetic || t.field == Field::quarantined) ? 1u
                                                                                         : 2u;
            require(t.args.front().index() == type);
        }
        if (t.op == Op::range) {
            require(t.args[0] < t.args[1]);
        }
    }
    require(depth == 1);
}

Matches Filter::page(const Snapshot &s, std::size_t count, std::span<const Column> inputs,
                     std::optional<Resume> after, Limits l) const {
    require(count > 0);
    l.check();
    for (auto &c : inputs) {
        c.validate(s.version(), l);
    }
    std::size_t start = 0;
    if (after) {
        require(after->query == query_ && after->snapshot == s.version() && s.find(after->last));
        start = s.lower_bound(after->last) + 1;
    }
    Matches out;
    std::size_t bytes = 0;
    l.charge(bytes, terms_.size(), sizeof(Truth));
    Evaluation evaluation(terms_, inputs, l, bytes);
    const bool need_objects = match_ != Match::sample || evaluation.needs_count;
    for (auto i = start; i < s.size(); ++i) {
        l.check(out.examined + 1);
        auto r = s.at(i);
        if (need_objects) {
            evaluation.group_objects(r, l, bytes);
        }
        const auto result = evaluation.match(r, match_, l);
        ++out.examined;
        if (result == Truth::unknown) {
            ++out.unknown;
        }
        if (result == Truth::yes) {
            l.emit(out.items.size() + 1);
            l.charge(bytes, 1, sizeof(Subject));
            out.items.push_back({r.ref});
        }
        if ((out.items.size() == count || out.examined == l.rows) && i + 1 < s.size()) {
            out.next = Resume{s.version(), query_, r.ref.key};
            return out;
        }
    }
    out.complete = s.manifest().complete;
    return out;
}

} // namespace didpix::data
