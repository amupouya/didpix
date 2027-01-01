#include <didpix/apps/cleaner/duplicates.hpp>
#include <didpix/img/quality.hpp>
#include <algorithm>
#include <bit>
#include <cmath>
#include <functional>
#include <numeric>
#include <optional>

namespace didpix::apps::cleaner {

namespace {
template <class Rows, class Key>
void require_unique(Rows &rows, Key key) {
    if (!std::ranges::is_sorted(rows, {}, key)) {
        std::ranges::sort(rows, {}, key);
    }
    if (std::ranges::adjacent_find(rows, {}, key) != rows.end()) {
        throw std::invalid_argument("Repeated sample key");
    }
}

// Exact matches need no band search. Build chains backwards, so ordered
// samples produce lexicographic pairs without sorting either rows or hits.
// A probe limit bounds work on clustered keys. Fall back before emitting or
// consuming the comparison budget if the table cannot separate the hashes.
bool exact_chains(std::span<const Print> prints, std::vector<std::uint32_t> &next,
                  const data::Limits &limits) {
    const auto n = static_cast<std::uint32_t>(prints.size());
    const auto capacity = std::bit_ceil(2u * n);
    std::vector<std::uint32_t> heads(capacity, n);
    for (auto i = n; i-- > 0;) {
        if (i % 4096 == 0) {
            limits.check();
        }
        const auto h = prints[i].hash;
        const auto mixed = (h ^ (h >> 32)) * 0x9e3779b97f4a7c15ULL;
        auto slot = static_cast<std::uint32_t>(mixed >> (64 - std::countr_zero(capacity)));
        for (unsigned probes = 0; heads[slot] != n && prints[heads[slot]].hash != h; ++probes) {
            if (probes == 63) {
                return false;
            }
            slot = (slot + 1) & (capacity - 1);
        }
        next[i] = heads[slot];
        heads[slot] = i;
    }
    return true;
}

void order_pairs(std::vector<Pair> &out) {
    std::ranges::sort(out, {}, [](const Pair &p) { return std::pair{p.first, p.second}; });
}

bool exact_pairs(std::span<const Print> prints, const data::Limits &limits, std::vector<Pair> &out,
                 const auto &emit) {
    const auto n = prints.size();
    if (!n) {
        return true;
    }
    // At most 4n heads and n links (32-bit positions) fit the charged
    // Print budget. Reuse the link storage for unordered identity checks.
    std::vector<std::uint32_t> next(n);
    const bool ordered =
        std::ranges::adjacent_find(prints, std::greater_equal{},
                                   [](const Print &p) { return p.ref.key; }) == prints.end();
    if (!ordered) {
        std::iota(next.begin(), next.end(), 0u);
        require_unique(next, [&](auto i) { return prints[i].ref.key; });
    }
    if (!exact_chains(prints, next, limits)) {
        return false;
    }
    for (size_t i = 0; i < n; ++i) {
        if (i % 4096 == 0) {
            limits.check();
        }
        for (size_t j = next[i]; j != n; j = next[j]) {
            emit(prints[i], prints[j]);
        }
    }
    if (!ordered) {
        order_pairs(out);
    }
    return true;
}

} // namespace

Print fingerprint(data::Ref ref, img::View gray) {
    return {ref, img::phash(gray)};
}

std::vector<Pair> candidates(std::span<const Print> prints, unsigned radius,
                             std::size_t comparisons, data::Limits limits) {
    if (radius > 63) {
        throw std::invalid_argument("Expected a Hamming radius below 64");
    }
    limits.check(prints.size());
    std::size_t bytes = 0;
    limits.charge(bytes, prints.size(), sizeof(Print));
    std::vector<Pair> out;
    // At most r bit errors leave one of r+1 disjoint bands unchanged.
    // Count each collision, but emit only on the first shared band.
    std::vector<img::Hash> bands;
    const auto consider = [&](const Print &a, const Print &b) {
        if (!comparisons) {
            throw std::length_error("Candidate comparison budget exhausted");
        }
        --comparisons;
        const auto diff = a.hash ^ b.hash;
        const int distance = diff ? img::hamming(a.hash, b.hash) : 0;
        if (distance > static_cast<int>(radius) ||
            std::ranges::any_of(bands, [diff](auto prior) { return !(prior & diff); })) {
            return;
        }
        limits.emit(out.size() + 1);
        limits.charge(bytes, 1, sizeof(Pair));
        const auto [left, right] = std::minmax(a.ref, b.ref);
        out.push_back({left, right, distance});
    };
    if (!radius && prints.size() <= (1u << 30) && exact_pairs(prints, limits, out, consider)) {
        return out;
    }

    // A direct band index needs one link per print and one head per
    // possible band value. Keep both inside the previous row-copy budget.
    const unsigned bits = (64 + radius) / (radius + 1);
    const size_t bins = bits <= 16 ? size_t{1} << bits : 0;
    const bool indexed = bins && bins <= bytes / sizeof(size_t) - prints.size();
    std::vector<size_t> links, heads;
    std::vector<Print> rows;
    if (indexed) {
        links.resize(prints.size());
        std::iota(links.begin(), links.end(), 0);
        auto key = [&](size_t i) { return prints[i].ref.key; };
        require_unique(links, key);
        heads.resize(bins);
    } else {
        rows.assign(prints.begin(), prints.end());
        require_unique(rows, [](const Print &p) { return p.ref.key; });
    }

    for (unsigned b = 0; b <= radius; ++b) {
        limits.check();
        unsigned start = 64 * b / (radius + 1), end = 64 * (b + 1) / (radius + 1);
        auto mask = (~img::Hash{0} >> (64 - (end - start))) << start;
        if (indexed) {
            std::ranges::fill(heads, prints.size());
            for (size_t i = 0; i < prints.size(); ++i) {
                limits.check();
                auto &head = heads[(prints[i].hash & mask) >> start];
                for (auto j = head; j != prints.size(); j = links[j]) {
                    consider(prints[i], prints[j]);
                }
                links[i] = head;
                head = i;
            }
        } else {
            std::ranges::sort(rows, {}, [mask](const Print &p) { return p.hash & mask; });
            for (size_t i = 0; i < rows.size(); ++i) {
                limits.check();
                for (size_t j = i + 1; j < rows.size() && !((rows[i].hash ^ rows[j].hash) & mask);
                     ++j) {
                    consider(rows[i], rows[j]);
                }
            }
        }
        bands.push_back(mask);
    }
    order_pairs(out);
    return out;
}

Comparison compare(Pair pair, img::View a, img::View b, double min_db) {
    if (pair.first.key == pair.second.key || pair.distance < 0 || pair.distance > 64 ||
        !std::isfinite(min_db) || min_db <= 0) {
        throw std::invalid_argument("Invalid pair or PSNR threshold");
    }
    auto db = img::psnr(a, b);
    if (std::isinf(db)) {
        return {pair, Match::exact, db};
    }
    return {pair, db >= min_db ? Match::near : Match::different, db};
}

data::Components groups(std::span<const data::Ref> samples, std::span<const Comparison> results,
                        bool include_near, data::Limits limits) {
    limits.check(results.size());
    std::vector<data::Membership> links;
    size_t bytes = 0;
    for (auto &r : results) {
        const auto &pair = r.pair;
        if (pair.first.key == pair.second.key || pair.distance < 0 || pair.distance > 64 ||
            r.match > Match::exact || !(r.psnr >= 0) ||
            (r.match == Match::exact) != std::isinf(r.psnr)) {
            throw std::invalid_argument("Inconsistent duplicate evidence");
        }
        if (r.match != Match::exact && !(include_near && r.match == Match::near)) {
            continue;
        }
        limits.charge(bytes, 2, sizeof(data::Membership));
        data::Group group{data::Relation::duplicate, 0, links.size() / 2};
        links.push_back({group, r.pair.first, group.id, true, std::nullopt});
        links.push_back({group, r.pair.second, group.id, true, std::nullopt});
    }
    constexpr data::Relation relation = data::Relation::duplicate;
    limits.bytes -= bytes;
    data::Components graph(samples, links, {&relation, 1}, limits);
    // Exact equality is transitive. A contradictory measurement anywhere
    // in the component invalidates it, even if the pair is not a tree edge.
    if (!include_near) {
        for (const auto &result : results) {
            if (result.match != Match::exact &&
                graph.leader(result.pair.first) == graph.leader(result.pair.second)) {
                throw std::invalid_argument("Conflicting pixel comparisons");
            }
        }
    }
    return graph;
}

} // namespace didpix::apps::cleaner
