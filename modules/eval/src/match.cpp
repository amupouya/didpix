#include <didpix/eval/match.hpp>

#include <algorithm>
#include <map>
#include <numeric>
#include <stdexcept>

namespace didpix::eval {
namespace {
struct Group {
    std::vector<size_t> refs;
    size_t seen = 0;
};

auto group(const auto &record, const Protocol &protocol) {
    return std::pair{record.key.sample, protocol.class_agnostic ? Id{0} : record.label};
}

// A sorted side needs only one ID per sample. For shuffled objects sort
// keys alone, keeping input ordinals intact for similarity and tie breaks.
template <class Record>
std::vector<Id> sample_ids(std::span<const Record> records, std::stop_token stop) {
    std::vector<Id> ids;
    std::vector<Key> keys;
    auto append = [&](Key key) {
        if (ids.empty() || ids.back() != key.sample) {
            ids.push_back(key.sample);
        }
    };
    for (size_t i = 0; i < records.size(); ++i) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Matching cancelled");
        }
        auto key = records[i].key;
        if (i && records[i - 1].key >= key) {
            keys.reserve(records.size());
            for (auto &row : records) {
                keys.push_back(row.key);
            }
            std::ranges::sort(keys);
            if (std::ranges::adjacent_find(keys) != keys.end()) {
                throw std::invalid_argument("Repeated object identity in sample");
            }
            ids.clear();
            for (auto sorted : keys) {
                append(sorted);
            }
            break;
        }
        append(key);
    }
    return ids;
}

size_t sample_count(std::span<const Id> left, std::span<const Id> right) {
    size_t count = left.size() + right.size();
    while (!left.empty() && !right.empty()) {
        const auto a = left.front(), b = right.front();
        count -= a == b;
        left = left.subspan(a <= b);
        right = right.subspan(b <= a);
    }
    return count;
}

struct Best {
    size_t index;
    double score;
    Use use;
};

bool prefer(const Best &a, const Best &b, Tie ties, std::span<const Truth> refs) {
    // Never let a stronger ignored overlap hide a valid positive.
    if ((a.use == Use::regular) != (b.use == Use::regular)) {
        return a.use == Use::regular;
    }
    if (a.score != b.score) {
        return a.score > b.score;
    }
    return ties == Tie::identity && refs[a.index].key < refs[b.index].key;
}

// A fixed ranking and candidate order keeps each cache slot tied to
// exactly one pair, even when assignments differ across thresholds.
struct Row {
    size_t prediction;
    std::span<const size_t> candidates;
    std::optional<Status> excluded;
};

struct Index {
    std::map<std::pair<Id, Id>, Group> groups;
    std::vector<Row> rows;
    size_t samples = 0, pairs = 0;
};

Index prepare(std::span<const Prediction> predictions, std::span<const Truth> refs,
              Protocol protocol, std::stop_token stop) {
    Index index;

    check_unit(protocol.confidence);
    if (protocol.ties != Tie::input && protocol.ties != Tie::identity) {
        throw std::invalid_argument("Invalid tie policy");
    }
    auto check = [&] {
        if (stop.stop_requested()) {
            throw std::runtime_error("Matching cancelled");
        }
    };
    check();
    auto &groups = index.groups;
    index.samples = sample_count(sample_ids(refs, stop), sample_ids(predictions, stop));
    for (size_t i = 0; i < refs.size(); ++i) {
        check();
        const auto &r = refs[i];
        if (r.use < Use::regular || r.use > Use::crowd) {
            throw std::invalid_argument("Invalid reference use");
        }
        groups[group(r, protocol)].refs.push_back(i);
    }
    auto precedes = [&](size_t i, size_t j) {
        const auto &a = predictions[i];
        const auto &b = predictions[j];
        if (a.score != b.score) {
            return a.score > b.score;
        }
        return protocol.ties == Tie::identity ? a.key < b.key : i < j;
    };
    bool ranked = true;
    for (size_t i = 0; i < predictions.size(); ++i) {
        check();
        check_unit(predictions[i].score);
        if (i && ranked && precedes(i, i - 1)) {
            ranked = false;
        }
    }
    std::vector<size_t> order;
    if (!ranked) {
        order.resize(predictions.size());
        std::iota(order.begin(), order.end(), 0);
        std::ranges::sort(order, precedes);
    }

    index.rows.reserve(predictions.size());
    for (size_t rank = 0; rank < predictions.size(); ++rank) {
        const auto i = ranked ? rank : order[rank];
        const auto &p = predictions[i];
        if (p.score < protocol.confidence) {
            index.rows.push_back({i, {}, Status::below});
            continue;
        }
        auto &g = groups[group(p, protocol)];
        if (g.seen++ >= protocol.max_detections) {
            index.rows.push_back({i, {}, Status::limited});
            continue;
        }
        if (g.refs.size() > protocol.max_pairs - index.pairs) {
            throw std::length_error("Pair budget exhausted");
        }
        index.pairs += g.refs.size();
        index.rows.push_back({i, g.refs, {}});
    }
    return index;
}

Matches assign(const Index &index, std::span<const Prediction> predictions,
               std::span<const Truth> refs, const Similarity &quality, Protocol protocol,
               std::span<double> cache, std::stop_token stop) {
    auto check = [&] {
        if (stop.stop_requested()) {
            throw std::runtime_error("Matching cancelled");
        }
    };
    Matches out{protocol, index.samples, 0, {}, {}};
    out.events.reserve(index.rows.size());
    std::vector<bool> used(refs.size());
    for (const auto &row : index.rows) {
        check();
        auto i = row.prediction;
        const auto &p = predictions[i];
        if (row.excluded) {
            out.events.push_back({*row.excluded, p, {}, {}});
            continue;
        }
        std::optional<Best> best;
        for (auto j : row.candidates) {
            const auto slot = out.pairs++;
            if ((slot & 1023) == 0) {
                check();
            }
            if (used[j]) {
                continue;
            }
            double score = slot < cache.size() ? cache[slot] : -1;
            if (score < 0) {
                score = quality(i, j);
                check_unit(score);
                if (slot < cache.size()) {
                    cache[slot] = score;
                }
            }
            Best candidate{j, score, refs[j].use};
            if (candidate.score >= protocol.overlap &&
                (!best || prefer(candidate, *best, protocol.ties, refs))) {
                best = candidate;
            }
        }
        if (!best) {
            ++out.counts.fp;
            out.events.push_back({Status::extra, p, {}, {}});
            continue;
        }
        used[best->index] = best->use != Use::crowd;
        bool hit = best->use == Use::regular;
        if (hit) {
            ++out.counts.tp;
        }
        out.events.push_back(
            {hit ? Status::hit : Status::ignored, p, refs[best->index], best->score});
    }
    for (size_t j = 0; j < refs.size(); ++j) {
        if (!used[j] && refs[j].use == Use::regular) {
            ++out.counts.fn;
            out.events.push_back({Status::miss, {}, refs[j], {}});
        }
    }
    check();
    return out;
}
} // namespace

Matches match(std::span<const Prediction> predictions, std::span<const Truth> refs,
              const Similarity &quality, Protocol protocol, std::stop_token stop) {
    check_unit(protocol.overlap);
    if (!quality) {
        throw std::invalid_argument("Missing similarity");
    }
    auto index = prepare(predictions, refs, protocol, stop);
    return assign(index, predictions, refs, quality, protocol, {}, stop);
}

void sweep(std::span<const Prediction> predictions, std::span<const Truth> refs,
           const Similarity &quality, Protocol base, std::span<const double> thresholds,
           const MatchSink &sink, std::stop_token stop, size_t cache_limit) {
    if (!quality || !sink || thresholds.empty()) {
        throw std::invalid_argument("Missing score, consumer or grid");
    }
    double previous = -1;
    for (double t : thresholds) {
        check_unit(t);
        if (t <= previous) {
            throw std::invalid_argument("Expected increasing thresholds");
        }
        previous = t;
    }
    auto index = prepare(predictions, refs, base, stop);
    std::vector<double> cache(thresholds.size() > 1 ? std::min(cache_limit, index.pairs) : 0, -1);
    for (double t : thresholds) {
        base.overlap = t;
        sink(assign(index, predictions, refs, quality, base, cache, stop));
    }
}
} // namespace didpix::eval
