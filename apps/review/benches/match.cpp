#include "check.hpp"
#include <didpix/apps/review/match.hpp>
#include <algorithm>
#include <cstdlib>
#include <fstream>

namespace didpix::apps::review {
namespace {
void MatchReviewedBoxes(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Box> a, b;
    for (unsigned i = 0; i < n; ++i) {
        geo::XYXY rect{2. * i, 0, 2. * i + 1, 1};
        a.push_back({{i + 1, 1}, i % 32, rect});
        b.push_back({{i + 1, 2}, i % 32, rect});
    }
    bench::measure(state, n, [&] {
        auto out = match({}, {1, 1}, a, {2, 1}, b);
        return out.rows.size() == n && out.pairs == size_t(n) * n / 32 &&
               !out.rows.back().disputed();
    });
}

BENCHMARK(MatchReviewedBoxes)->Arg(1024)->Arg(8192);

// An edited pass changes every fourth class. The second pass must recover
// these objects by location even when both sets are supplied out of order.
void ReconcileRows(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Box> a, b;
    for (unsigned i = 0; i < n; ++i) {
        const double y = 16. * i;
        a.push_back({{i + 1, 1}, i % 16, {0, y, 10, y + 10}});
        b.push_back({{i + 1, 2}, i % 4 ? i % 16 : 17, {1, y, 11, y + 10}});
    }
    std::reverse(b.begin(), b.end());
    bench::measure(state, n, [&] {
        auto result = match({}, {1, 1}, a, {2, 1}, b);
        return result.rows.size() == n && !result.rows.front().disputed() &&
               result.rows[3 * n / 4].category;
    });
    const auto result = match({}, {1, 1}, a, {2, 1}, b);
    for (const auto &row : result.rows) {
        if (!row.observed || !row.reference ||
            row.observed->object.id != row.reference->object.id ||
            row.category != (row.observed->object.id % 4 == 1) || row.overlap != 9. / 11) {
            state.SkipWithError("Wrong reassociation or class disagreement");
            return;
        }
    }
}

BENCHMARK(ReconcileRows)->Arg(512)->Arg(4096);

// Use the same optional COCO mosaic as the NMS benchmark. The atlas has
// no labels. A single shared class stresses the spatial association path.
void ReviewAtlas(benchmark::State &state) {
    std::ifstream input(std::getenv("DIDPIX_BENCH_NMS"));
    size_t count{}, kept{};
    if (!(input >> count >> kept) || count == 0 || count > 65535) {
        state.SkipWithError("Invalid review atlas");
        return;
    }
    std::vector<Box> a;
    for (size_t i = 0; i < count; ++i) {
        geo::XYXY b{};
        double score{};
        if (!(input >> b.x1 >> b.y1 >> b.x2 >> b.y2 >> score)) {
            state.SkipWithError("Incomplete review atlas");
            return;
        }
        a.push_back({{i + 1, 1}, 1, b});
    }
    const auto b = a;
    const Thresholds limits{.pairs = count * count};
    bench::measure(state, count, [&] {
        auto result = match({}, {1, 1}, a, {2, 1}, b, limits);
        return result.pairs == count * count && result.rows.size() == count &&
               result.rows.back().overlap == 1;
    });
    auto result = match({}, {1, 1}, a, {2, 1}, b, limits);
    for (size_t i = 0; i < count; ++i) {
        const auto &row = result.rows[i];
        if (!row.observed || !row.reference || row.observed->object.id != i + 1 ||
            row.reference->object.id != i + 1 || row.overlap != 1) {
            state.SkipWithError("Mismatched COCO atlas identity");
            return;
        }
    }
}

[[maybe_unused]] const auto atlas = std::getenv("DIDPIX_BENCH_NMS")
                                        ? benchmark::RegisterBenchmark("ReviewAtlas", ReviewAtlas)
                                        : nullptr;
} // namespace
} // namespace didpix::apps::review
