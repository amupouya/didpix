#include <didpix/apps/review/queue.hpp>
#include <algorithm>
#include <cmath>
#include <map>
#include <random>

namespace didpix::apps::review {

namespace {

// Use a fixed engine and rejection sampling so library-specific distribution
// implementations cannot change a queue. Start in canonical sample order.
void shuffle(std::vector<size_t> &pool, data::Id seed) {
    std::mt19937_64 random(seed);
    for (std::uint64_t n = pool.size(); n > 1; --n) {
        auto draw = random();
        while (draw < (-n) % n) {
            draw = random();
        }
        std::swap(pool[n - 1], pool[draw % n]);
    }
}

struct Row {
    size_t group;
    bool used = false, seen = false, diverse = false;
    std::span<const float> embedding = {};
    std::array<std::optional<size_t>, 2> quotas = {};
};

// Reorder only the positions of shortlisted group representatives.
// Track nearest distance incrementally instead of storing a pair matrix.
void diversify(std::span<size_t> pool, std::vector<Row> &rows, const Config &config,
               data::Limits limits) {
    struct Candidate {
        size_t position, index;
        double distance;
    };

    std::vector<Candidate> list;
    for (size_t p = 0; p < pool.size() && list.size() < config.shortlist; ++p) {
        auto i = pool[p];
        auto &group = rows[rows[i].group];
        if (group.seen || rows[i].embedding.empty()) {
            continue;
        }
        group.seen = true;
        list.push_back({p, i, INFINITY});
    }
    for (auto &c : list) {
        rows[rows[c.index].group].seen = false;
    }
    size_t remaining = config.max_features;
    for (size_t i = 0; i + 1 < list.size(); ++i) {
        limits.check();
        auto a = rows[list[i].index].embedding;
        size_t far = i + 1;
        for (size_t j = i + 1; j < list.size(); ++j) {
            auto b = rows[list[j].index].embedding;
            if (a.size() > remaining) {
                throw std::length_error("Diversity comparison budget exceeded");
            }
            remaining -= a.size();
            double d = 0;
            for (size_t k = 0; k < a.size(); ++k) {
                double delta = double(a[k]) - b[k];
                d += delta * delta;
            }
            list[j].distance = std::min(list[j].distance, d);
            if (list[j].distance > list[far].distance) {
                far = j;
            }
        }
        std::swap(list[i + 1].index, list[far].index);
        std::swap(list[i + 1].distance, list[far].distance);
    }
    for (auto &c : list) {
        rows[c.index].diverse = pool[c.position] != c.index;
        pool[c.position] = c.index;
    }
}

struct Bucket {
    std::vector<size_t> members;
};

std::vector<Bucket> quotas(Queue &out, std::span<const Member> members,
                           std::span<const size_t> work, std::span<Row> rows) {
    if (out.config.quotas.empty()) {
        return {};
    }
    out.coverage.reserve(out.config.quotas.size());
    std::map<std::pair<Axis, data::Id>, size_t> index;
    std::vector<Bucket> buckets(out.config.quotas.size());
    for (auto q : out.config.quotas) {
        if (q.axis < Axis::category || q.axis > Axis::source ||
            !index.emplace(std::pair{q.axis, q.id}, index.size()).second) {
            throw std::invalid_argument("Invalid or repeated quota");
        }
        out.coverage.push_back({q, 0});
    }
    for (auto i : work) {
        auto &s = members[i].sample;
        auto add = [&](Axis a, data::Id id) {
            auto it = index.find({a, id});
            if (it == index.end()) {
                return;
            }
            rows[i].quotas[static_cast<size_t>(a)] = it->second;
            buckets[it->second].members.push_back(i);
        };
        if (s.category) {
            add(Axis::category, *s.category);
        }
        add(Axis::source, s.source);
    }
    return buckets;
}

void allocate(Queue &out, const Scope &scope, std::span<const Score> scores,
              std::vector<size_t> &pool, std::vector<Row> &rows, Slots capacity,
              data::Limits limits, bool has_signals) {
    auto members = scope.members();
    auto take = [&](size_t i, Reason why, std::optional<Quota> quota = {}) {
        auto &row = rows[i];
        auto &seen = rows[row.group].seen;
        out.items.push_back({members[i].sample, members[i].group,
                             scores.empty() ? Score{} : scores[i], why, seen, quota});
        row.used = seen = true;
        if (why != Reason::audit) {
            for (auto slot : row.quotas) {
                if (slot) {
                    ++out.coverage[*slot].actual;
                }
            }
        }
    };
    for (size_t i = 0; i < capacity.audit; ++i) {
        take(pool[i], Reason::audit);
    }
    auto work = std::span(pool).subspan(capacity.audit);
    if (out.config.mode == Mode::uniform) {
        for (auto i : work.first(capacity.work())) {
            take(i, Reason::uniform);
        }
        return;
    }
    // Stable sorting preserves the seeded order among rows with no measurement.
    if (has_signals) {
        const auto higher = [&](size_t i, size_t j) {
            auto a = scores[i].priority, b = scores[j].priority;
            if (a != b) {
                return a > b;
            }
            return a && i < j;
        };
        // With one measured item per group and no secondary constraints,
        // the first k rows of this total order are the complete work queue.
        const auto k = capacity.work();
        if (!out.config.shortlist && out.config.quotas.empty() && k < work.size() / 2 &&
            std::ranges::all_of(
                pool,
                [&](size_t i) { return rows[i].group == i && scores[i].priority.has_value(); })) {
            std::partial_sort(work.begin(), work.begin() + k, work.end(), higher);
            for (auto i : work.first(k)) {
                limits.check();
                take(i, Reason::priority);
            }
            return;
        }
        std::stable_sort(work.begin(), work.end(), higher);
    }
    if (out.config.shortlist) {
        diversify(work, rows, out.config, limits);
    }
    auto buckets = quotas(out, members, work, rows);
    for (bool repeat : {false, true}) {
        for (size_t k = 0; k < buckets.size(); ++k) {
            limits.check();
            auto &q = out.coverage[k];
            for (auto i : buckets[k].members) {
                if (out.items.size() == capacity.total || !q.shortfall()) {
                    break;
                }
                if (!rows[i].used && (repeat || !rows[rows[i].group].seen)) {
                    take(i, Reason::quota, q.requested);
                }
            }
        }
        for (auto i : work) {
            if (out.items.size() == capacity.total) {
                return;
            }
            limits.check();
            if (rows[i].used || (!repeat && rows[rows[i].group].seen)) {
                continue;
            }
            auto why = scores[i].priority ? Reason::priority : Reason::fallback;
            take(i, rows[i].diverse ? Reason::diversity : why);
        }
    }
}

} // namespace

std::string_view explain(Reason reason) {
    switch (reason) {
    case Reason::audit:
        return "Uniform audit before ranking";
    case Reason::uniform:
        return "Seeded uniform baseline";
    case Reason::quota:
        return "Underfilled class or source quota";
    case Reason::priority:
        return "Weighted cohort risk";
    case Reason::diversity:
        return "Embedding diversity on the shortlist";
    case Reason::fallback:
        return "Seeded fallback without usable signals";
    }
    throw std::invalid_argument("Unknown review reason");
}

Queue choose(const Scope &scope, Config config, std::span<const Evidence> signals,
             std::span<const Embedding> embeddings, data::Limits limits) {
    limits.check(scope.members().size());
    limits.check(embeddings.size());
    limits.check(config.quotas.size());
    if (config.mode < Mode::uniform || config.mode > Mode::ranked ||
        (config.mode == Mode::uniform && (!config.quotas.empty() || config.shortlist)) ||
        (!embeddings.empty() && (!config.profile || !config.shortlist))) {
        throw std::invalid_argument("Invalid selection policy");
    }
    auto capacity = slots(config.budget, scope.eligible());
    auto members = scope.members();
    size_t bytes = 0;
    limits.charge(bytes, members.size(), sizeof(Row) + sizeof(size_t) * 5);
    limits.charge(bytes, capacity.total, sizeof(Pick));
    limits.charge(bytes, members.size() - scope.eligible(), sizeof(Member));
    limits.charge(bytes, config.quotas.size(), sizeof(Coverage) + sizeof(Bucket));
    limits.emit(capacity.total + members.size() - scope.eligible());
    auto scoring_limits = limits;
    scoring_limits.bytes -= bytes;
    scoring_limits.output = members.size();
    std::vector<Score> scores;
    if (config.mode == Mode::ranked || !signals.empty()) {
        scores = rank(scope, signals, config.scoring, scoring_limits);
    }
    Queue out{scope.snapshot(), std::move(config), capacity.audit, {}, {}, {}};
    out.items.reserve(capacity.total);
    out.excluded.reserve(members.size() - scope.eligible());
    std::vector<Row> rows(members.size());
    std::vector<size_t> pool;
    pool.reserve(scope.eligible());
    for (size_t i = 0; i < members.size(); ++i) {
        if (members[i].exclusion != Exclusion::none) {
            out.excluded.push_back(members[i]);
            continue;
        }
        rows[i].group =
            members[i].group == members[i].sample.ref ? i : scope.index(members[i].group);
        pool.push_back(i);
    }
    size_t dimension = 0;
    for (auto &e : embeddings) {
        limits.check();
        auto &r = rows[scope.index(e.ref)];
        if (!r.embedding.empty() || e.values.empty() ||
            (dimension && e.values.size() != dimension) ||
            !std::ranges::all_of(e.values, [](float x) { return std::isfinite(x); })) {
            throw std::invalid_argument("Invalid embedding row");
        }
        dimension = e.values.size();
        r.embedding = e.values;
    }
    shuffle(pool, out.config.seed);
    allocate(out, scope, scores, pool, rows, capacity, limits, !signals.empty());
    limits.check();
    return out;
}

} // namespace didpix::apps::review
