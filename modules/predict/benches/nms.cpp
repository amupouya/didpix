#include "check.hpp"
#include <didpix/predict/nms.hpp>
#include <cstdlib>
#include <fstream>

namespace didpix::predict {
namespace {
void SuppressDuplicates(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Region> rows;
    for (unsigned i = 0; i < n; ++i) {
        rows.push_back({{1, 2}, 0, i, {8, .9, 1}, {0, 0, 10, 10}});
    }
    bench::measure(state, n, [&] {
        auto out = nms(rows);
        return out.kept.size() == 1 && out.suppressed.size() == n - 1;
    });
}

BENCHMARK(SuppressDuplicates)->Arg(64)->Arg(4096);

// Each block is a permutation of all 64 scores. The earliest maximum
// must suppress every other duplicate, including later ties.
void UnsortedDuplicates(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Region> rows;
    rows.reserve(n);
    for (unsigned i = 0; i < n; ++i) {
        rows.push_back({{1, 2}, 0, i, {8, double((i * 17) % 64) / 64, 1}, {0, 0, 10, 10}});
    }
    bench::measure(state, n, [&] {
        auto result = nms(rows);
        return result.kept.size() == 1 && result.kept.front() == 15 &&
               result.suppressed.size() == n - 1;
    });
}

BENCHMARK(UnsortedDuplicates)->Arg(64)->Arg(4096);

// A large mosaic keeps many objects. Interleaving cells prevents
// accidentally favoring traversals in raster order.
void Mosaic(benchmark::State &state) {
    const auto count = static_cast<unsigned>(state.range(0));
    const auto copies = static_cast<unsigned>(state.range(1));
    std::vector<Region> rows;
    rows.reserve(count * copies);
    for (unsigned i = 0; i < count; ++i) {
        const auto id = (i * 733) % count;
        const double x = 32.0 * (id % 128), y = 32.0 * (id / 128);
        for (unsigned j = 0; j < copies; ++j) {
            rows.push_back({{5, 1}, j, i, {3, .9, 0}, {x, y, x + 24, y + 20}});
        }
    }
    bench::measure(state, rows.size(), [&] {
        const auto out = nms(rows, {.max_kept = count + 1});
        return out.kept.size() == count && out.kept.back() == (count - 1) * copies &&
               out.suppressed.size() == count * (copies - 1) && out.limited.empty();
    });
}

BENCHMARK(Mosaic)->Args({1024, 1})->Args({4096, 4})->Args({32768, 1});

// Replay prepared boxes and compare every surviving source index with
// the independent oracle written by the optional fixture generator.
void CocoAtlas(benchmark::State &state) {
    std::ifstream input(std::getenv("DIDPIX_BENCH_NMS"));
    size_t n{}, k{};
    if (!(input >> n >> k) || n == 0 || k == 0 || k > n || n > (1u << 20)) {
        state.SkipWithError("Invalid NMS fixture header");
        return;
    }
    std::vector<Region> rows(n);
    for (auto &row : rows) {
        auto &b = row.bounds;
        input >> b.x1 >> b.y1 >> b.x2 >> b.y2 >> row.score.value;
    }
    std::vector<size_t> expected(k);
    for (auto &id : expected) {
        input >> id;
    }
    if (!input) {
        state.SkipWithError("Incomplete NMS fixture");
        return;
    }
    bench::measure(state, n, [&] {
        auto result = nms(rows, {.class_agnostic = true, .max_kept = n});
        return result.kept == expected && result.suppressed.size() == n - k;
    });
}

[[maybe_unused]] const auto atlas = std::getenv("DIDPIX_BENCH_NMS")
                                        ? benchmark::RegisterBenchmark("CocoAtlas", CocoAtlas)
                                        : nullptr;

// Exclude suppression from the timing. Each winner has one equally weighted neighbor.
void VoteBoxes(benchmark::State &state) {
    const auto n = static_cast<size_t>(state.range(0));
    std::vector<Region> rows;
    Selection selection;
    for (size_t i = 0; i < n; ++i) {
        double x = 20. * i;
        rows.push_back({{1, 1}, 0, i * 2, {1, .75, 0}, {x, 0, x + 10, 10}});
        rows.push_back({{1, 1}, 0, i * 2 + 1, {1, .75, 0}, {x + 1, 0, x + 11, 10}});
        selection.kept.push_back(i * 2);
        selection.suppressed.push_back({i * 2, i * 2 + 1, 9. / 11});
    }
    bench::measure(state, rows.size(), [&] {
        auto result = voted_boxes(rows, selection, .65);
        return result.size() == n && result.front().bounds.x1 == .5 &&
               result.back().bounds.x1 == 20. * (n - 1) + .5;
    });
}

BENCHMARK(VoteBoxes)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::predict
