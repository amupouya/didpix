#include <didpix/data/change.hpp>
#include <algorithm>

namespace didpix::data {

Rejected::Rejected(Rejection why, std::optional<Key> k)
    : std::runtime_error("Dataset change rejected"), reason(why), key(k) {}

struct Dataset::State {
    Snapshot snapshot;
    std::shared_ptr<const Tables> tables;
    std::shared_ptr<const std::vector<Key>> retired;
};

namespace {

void require(bool ok, Rejection why, std::optional<Key> key = {}) {
    if (!ok) {
        throw Rejected(why, key);
    }
}

std::size_t charge_tables(const Tables &t, Limits l) {
    std::size_t used = 0;
    auto charge = [&](auto &v) {
        l.charge(used, v.size(), sizeof(typename std::decay_t<decltype(v)>::value_type));
    };
    charge(t.groups);
    charge(t.nodes);
    charge(t.edges);
    charge(t.assignments);
    charge(t.partitions);
    charge(t.hard);
    charge(t.banned);
    charge(t.support);
    charge(t.quotas);
    return used;
}

void documents(const Snapshot &snapshot, Limits l) {
    l.check(snapshot.size());
    std::vector<Version> heads;
    std::size_t bytes = 0;
    for (std::size_t i = 0; i < snapshot.blocks(); ++i) {
        for (auto &r : snapshot.block(i).rows()) {
            l.check();
            for (auto &doc : r.documents) {
                if (snapshot.manifest().schema) {
                    require(doc.schema == snapshot.manifest().schema->revision, Rejection::schema,
                            r.ref.key);
                }
                l.charge(bytes, 1, sizeof(Version));
                heads.push_back(doc.head);
            }
        }
    }
    std::ranges::sort(heads);
    for (std::size_t i = 1; i < heads.size(); ++i) {
        require(heads[i - 1].id != heads[i].id || heads[i - 1] == heads[i], Rejection::document);
    }
}

void validate(const Snapshot &s, const Tables &t, Limits l) {
    auto &m = s.manifest();
    require(m.complete, Rejection::incomplete);
    require((m.groups || t.groups.empty()) && (m.lineage || (t.nodes.empty() && t.edges.empty())) &&
                (m.partitions ||
                 (t.assignments.empty() && t.partitions.empty() && t.banned.empty() &&
                  t.hard.empty() && t.support.empty() && t.quotas.empty() && !t.chronological)),
            Rejection::auxiliary);
    if (!m.groups && !m.lineage && !m.partitions) {
        return;
    }
    l.check(s.size());
    std::size_t bytes = 0;
    l.charge(bytes, s.size(), sizeof(Ref));
    l.bytes -= bytes;
    std::vector<Ref> keys;
    keys.reserve(s.size());
    for (std::size_t i = 0; i < s.blocks(); ++i) {
        for (auto &r : s.block(i).rows()) {
            keys.push_back(r.ref);
        }
    }
    std::optional<Lineage> graph;
    if (m.lineage) {
        graph.emplace(t.nodes, t.edges, l);
        for (auto r : keys) {
            require(graph->find(r) != nullptr, Rejection::auxiliary, r.key);
        }
    }
    if (m.partitions) {
        require(t.assignments.size() == s.size(), Rejection::incomplete);
        for (auto &a : t.assignments) {
            auto row = s.find(a.member.key);
            require(row && row->ref == a.member && (!row->quarantined || a.excluded),
                    Rejection::auxiliary, a.member.key);
        }
        Split split(t.assignments, t.groups, graph ? &*graph : nullptr,
                    {t.partitions, t.hard, t.banned, t.support, t.quotas, t.chronological, t.gap},
                    l);
        require(split.report().valid(), Rejection::protected_partition);
    } else if (m.groups) {
        Groups groups(keys, t.groups, l);
    }
}

bool closed(const Tables &t, const Assignment &a) {
    return a.assigned && std::ranges::any_of(t.partitions, [&](auto &p) {
               return p.id == *a.assigned && p.closed;
           });
}

void check_locks(const Tables &old, const Tables &next, Limits l) {
    if (old.partitions.empty()) {
        return;
    }
    // A replacement may strengthen grouping, but cannot bypass a locked policy.
    for (auto rule : old.hard) {
        require(std::ranges::find(next.hard, rule) != next.hard.end(),
                Rejection::protected_partition);
    }
    std::size_t bytes = 0;
    l.charge(bytes, old.assignments.size(), sizeof(const Assignment *));
    l.charge(bytes, next.assignments.size(), sizeof(const Assignment *));
    std::vector<const Assignment *> a, b;
    for (auto &x : old.assignments) {
        a.push_back(&x);
    }
    for (auto &x : next.assignments) {
        b.push_back(&x);
    }
    auto key = [](auto x) { return x->member.key; };
    std::ranges::sort(a, {}, key);
    std::ranges::sort(b, {}, key);
    for (auto &part : old.partitions) {
        if (part.closed) {
            require(std::ranges::any_of(next.partitions,
                                        [&](auto &p) { return p.id == part.id && p.closed; }),
                    Rejection::protected_partition);
        }
    }
    std::size_t i = 0, j = 0;
    while (i < a.size() || j < b.size()) {
        l.check();
        if (j == b.size() || (i < a.size() && key(a[i]) < key(b[j]))) {
            auto &x = *a[i++];
            require(!x.fixed && !closed(old, x), Rejection::protected_partition, x.member.key);
        } else if (i == a.size() || key(b[j]) < key(a[i])) {
            auto &y = *b[j++];
            require(!y.previous && !closed(old, y), Rejection::protected_partition, y.member.key);
        } else {
            auto &x = *a[i++];
            auto &y = *b[j++];
            require(
                x.assigned == y.previous && (!x.fixed || y.fixed) &&
                    (!(x.fixed || closed(old, x) || closed(old, y)) || x.assigned == y.assigned),
                Rejection::protected_partition, x.member.key);
        }
    }
}

bool same(const Sample &a, const Sample &b) {
    return a.ref == b.ref && a.alias == b.alias && a.locator == b.locator &&
           a.synthetic == b.synthetic && a.quarantined == b.quarantined &&
           a.labels_complete == b.labels_complete && a.metadata == b.metadata &&
           a.geometry == b.geometry && std::ranges::equal(a.slots, b.slots) &&
           std::ranges::equal(a.documents, b.documents) && std::ranges::equal(a.labels, b.labels) &&
           std::ranges::equal(a.coverage, b.coverage);
}

// Validate the expected heads even for a no-op. A stale write cannot become
// valid merely because its replacement happens to equal the current row.
const Sample *check_expected(const Dataset &base, const Write &write) {
    const Key k = write.key;
    auto old = base.snapshot().find(k);
    require(bool(old) == write.expected.has_value() &&
                (!old || old->ref.revision == write.expected),
            Rejection::stale, k);
    require(old || write.replacement, Rejection::missing, k);
    require(!std::ranges::binary_search(base.retired(), k), Rejection::reused, k);
    require(write.documents.size() == (old ? old->documents.size() : 0), Rejection::document, k);
    if (old) {
        for (auto &d : old->documents) {
            require(std::ranges::count(write.documents, d.head) == 1, Rejection::document, k);
        }
    }

    return old;
}

void check_replacement(const Sample *old, const Sample &row, Key k) {
    require(row.ref.key == k, Rejection::revision, k);
    require(!old || row.ref.revision > old->ref.revision, Rejection::revision, k);
    for (auto &doc : row.documents) {
        if (auto before = old ? old->document(doc.head.id) : nullptr) {
            require(doc.head.revision >= before->head.revision, Rejection::document, k);
        }
    }
}

std::shared_ptr<const Tables> next_tables(const Dataset &base, const Proposal &p,
                                          std::shared_ptr<const Tables> tables, Limits l,
                                          std::size_t &used) {
    const auto &s = base.snapshot();
    auto &current = base.tables();
    if (p.tables) {
        auto &t = *p.tables;
        auto &m = s.manifest();
        require(m.groups != p.next.groups || current.groups == t.groups, Rejection::auxiliary);
        require(m.lineage != p.next.lineage ||
                    (current.nodes == t.nodes && current.edges == t.edges),
                Rejection::auxiliary);
        require(m.partitions != p.next.partitions || (!m.partitions && t.assignments.empty()),
                Rejection::auxiliary);
        if (m.partitions) {
            check_locks(current, t, l);
        }
        l.charge(used, charge_tables(t, l), 1);
        tables = std::make_shared<const Tables>(t);
    } else {
        require(s.manifest().partitions == p.next.partitions &&
                    s.manifest().groups == p.next.groups && s.manifest().lineage == p.next.lineage,
                Rejection::auxiliary);
    }

    return tables;
}

std::shared_ptr<const std::vector<Key>> retire_keys(std::shared_ptr<const std::vector<Key>> retired,
                                                    std::span<const Key> removed, Limits l,
                                                    std::size_t &used) {
    if (!removed.empty()) {
        l.charge(used, removed.size(), sizeof(Key) * 2);
        l.charge(used, retired->size(), sizeof(Key));
        std::vector<Key> all;
        all.reserve(removed.size() + retired->size());
        std::ranges::merge(*retired, removed, std::back_inserter(all));
        retired = std::make_shared<const std::vector<Key>>(std::move(all));
    }

    return retired;
}

} // namespace

Dataset::Dataset(Snapshot s, Tables t, std::vector<Key> retired, Limits l) {
    auto bytes = charge_tables(t, l);
    l.charge(bytes, retired.size(), sizeof(Key));
    l.charge(bytes, s.bytes(), 1);
    l.bytes -= bytes;
    std::ranges::sort(retired);
    require(std::ranges::adjacent_find(retired) == retired.end(), Rejection::duplicate);
    for (auto k : retired) {
        require(!s.find(k), Rejection::reused, k);
    }
    documents(s, l);
    validate(s, t, l);
    l.check();
    state_ = std::make_shared<State>(
        State{std::move(s), std::make_shared<const Tables>(std::move(t)),
              std::make_shared<const std::vector<Key>>(std::move(retired))});
}

Dataset::Dataset(std::shared_ptr<const State> s) : state_(std::move(s)) {}

const Snapshot &Dataset::snapshot() const & {
    return state_->snapshot;
}

const Tables &Dataset::tables() const & {
    return *state_->tables;
}

std::span<const Key> Dataset::retired() const & {
    return *state_->retired;
}

Preview::Preview(const Dataset &base, const Proposal &p, Limits l)
    : operation_(p.operation), expected_(p.expected), base_(base.state_), candidate_(base) {
    auto &s = base.snapshot();
    require(p.expected == s.version(), Rejection::stale);
    l.check(p.writes.size());
    require(p.next.complete, Rejection::incomplete);
    fields_ = compare(s.manifest(), p.next);
    std::size_t used = charge_tables(base.tables(), l);
    l.charge(used, base.retired().size(), sizeof(Key));
    l.charge(used, p.writes.size(), sizeof(const Write *) + sizeof(Patch) + sizeof(Difference));
    std::vector<const Write *> sorted;
    sorted.reserve(p.writes.size());
    for (auto &w : p.writes) {
        sorted.push_back(&w);
    }
    std::ranges::sort(sorted, {}, [](auto w) { return w->key; });
    std::vector<Patch> patches;
    patches.reserve(sorted.size());
    std::vector<Key> removed;
    bool check_docs = fields_.test(static_cast<std::size_t>(Aspect::schema));
    std::optional<Key> prior;
    for (auto w : sorted) {
        l.check();
        auto k = w->key;
        require(prior != k, Rejection::duplicate, k);
        prior = k;
        auto old = check_expected(base, *w);
        auto row = w->replacement ? &*w->replacement : nullptr;
        if (row) {
            if (old && same(*row, *old)) {
                continue;
            }
            check_replacement(old, *row, k);
        } else {
            removed.push_back(k);
        }
        const bool same_heads = row && old && std::ranges::equal(row->documents, old->documents);
        if (row && !same_heads && !row->documents.empty()) {
            check_docs = true;
        }
        if (same_heads && !old->documents.empty()) {
            // Annotation content cannot change under unchanged document heads.
            require(std::ranges::equal(row->labels, old->labels) &&
                        std::ranges::equal(row->coverage, old->coverage) &&
                        row->geometry == old->geometry,
                    Rejection::document, k);
        }
        l.emit(changes_.size() + 1);
        changes_.push_back(compare(old, row, true, l));
        patches.push_back({k, w->replacement});
    }
    if (p.retain_inverse) {
        before_ = base;
    }
    if (patches.empty() && fields_.none() && !p.tables) {
        return;
    }
    require(p.next.version.id == s.version().id && p.next.version.revision > s.version().revision,
            Rejection::revision);
    auto tables = next_tables(base, p, base.state_->tables, l, used);
    auto retired = retire_keys(base.state_->retired, removed, l, used);
    l.bytes -= used;
    auto next = s.derive(p.next, patches, copies_, l);
    // Shared blocks count once. Replaced blocks stay live while the base exists.
    std::size_t live = s.bytes();
    l.charge(live, copies_.copied_bytes, 1);
    l.charge(live, copies_.directory_bytes, 1);
    l.bytes -= live;
    if (check_docs) {
        documents(next, l);
    }
    validate(next, *tables, l);
    l.check();
    candidate_ = Dataset(std::make_shared<Dataset::State>(
        Dataset::State{std::move(next), std::move(tables), std::move(retired)}));
}

Dataset Preview::apply(const Dataset &current, Limits l) const {
    l.check();
    require(base_.lock() == current.state_, Rejection::stale);
    return candidate_;
}

Dataset Preview::compensate(const Dataset &current, Id revision, Limits l) const {
    l.check();
    require(current.state_ == candidate_.state_, Rejection::stale);
    require(before_.has_value(), Rejection::recovery);
    if (current.state_ == before_->state_) {
        return current;
    }
    auto m = before_->snapshot().manifest();
    require(revision > current.snapshot().version().revision, Rejection::revision);
    m.version.revision = revision;
    m.parents = {before_->snapshot().version(), current.snapshot().version()};
    CopyStats stats;
    auto restored = before_->snapshot().derive(std::move(m), {}, stats, l);
    auto retired = before_->state_->retired;
    std::vector<Key> additions;
    for (auto &d : changes_) {
        if (d.kind == Kind::added) {
            additions.push_back(d.after->key);
        }
    }
    if (!additions.empty()) {
        std::size_t bytes = 0;
        l.charge(bytes, retired->size(), sizeof(Key));
        l.charge(bytes, additions.size(), 2 * sizeof(Key));
        std::vector<Key> all;
        std::ranges::merge(*retired, additions, std::back_inserter(all));
        retired = std::make_shared<const std::vector<Key>>(std::move(all));
    }
    l.check();
    return Dataset(std::make_shared<Dataset::State>(
        Dataset::State{std::move(restored), before_->state_->tables, std::move(retired)}));
}

} // namespace didpix::data
