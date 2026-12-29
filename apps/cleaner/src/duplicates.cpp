#include <didpix/apps/cleaner/duplicates.hpp>
#include <didpix/img/quality.hpp>
#include <algorithm>
#include <cmath>

namespace didpix::apps::cleaner {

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
    std::vector<Print> rows(prints.begin(), prints.end());
    std::ranges::sort(rows, {}, &Print::ref);
    for (size_t i = 1; i < rows.size(); ++i) {
        if (rows[i - 1].ref.key == rows[i].ref.key) {
            throw std::invalid_argument("Repeated sample key");
        }
    }
    std::vector<Pair> out;
    // At most r bit errors leave one of r+1 disjoint bands unchanged.
    // Emit on the first shared band, avoiding a global table of previously seen pairs.
    std::vector<img::Hash> bands;
    for (unsigned b = 0; b <= radius; ++b) {
        limits.check();
        unsigned start = 64 * b / (radius + 1), end = 64 * (b + 1) / (radius + 1);
        auto mask = (~img::Hash{0} >> (64 - (end - start))) << start;
        std::ranges::sort(rows, {}, [mask](const Print &p) { return p.hash & mask; });
        for (size_t i = 0; i < rows.size(); ++i) {
            limits.check();
            for (size_t j = i + 1; j < rows.size(); ++j) {
                auto diff = rows[i].hash ^ rows[j].hash;
                if (diff & mask) {
                    break;
                }
                if (!comparisons) {
                    throw std::length_error("Candidate comparison budget exhausted");
                }
                --comparisons;
                int distance = img::hamming(rows[i].hash, rows[j].hash);
                if (distance > static_cast<int>(radius) ||
                    std::ranges::any_of(bands, [diff](auto prior) { return !(prior & diff); })) {
                    continue;
                }
                limits.emit(out.size() + 1);
                limits.charge(bytes, 1, sizeof(Pair));
                auto [a, bref] = std::minmax(rows[i].ref, rows[j].ref);
                out.push_back({a, bref, distance});
            }
        }
        bands.push_back(mask);
    }
    std::ranges::sort(out, {}, [](const Pair &p) { return std::pair{p.first, p.second}; });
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
        links.push_back({group, r.pair.first, group.id});
        links.push_back({group, r.pair.second, group.id});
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
