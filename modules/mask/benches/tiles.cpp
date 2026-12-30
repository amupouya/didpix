#include "check.hpp"
#include "fixture.hpp"
#include <didpix/mask/tiles.hpp>
#include <cstdlib>
#include <fstream>

namespace didpix::mask {
namespace {
void PartitionSquare(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const auto input = fixture::stripe({n, n}, 0, n);
    const auto side = n / 128;
    bench::measure(state, n * side, [&] {
        const auto t = partition(input, {128, 128}, {side * side, n * side});
        return t.size() == side * side && t.occupied({n - 1, n - 1});
    });
}

BENCHMARK(PartitionSquare)->Arg(1024)->Arg(4096)->Arg(8192);

void PartitionVolume(benchmark::State &state) {
    constexpr Shape shape{4095, 253, 33};
    std::vector<Run> rows;
    for (unsigned z = 0; z < shape.depth; ++z) {
        for (unsigned y = 0; y < shape.height; ++y) {
            rows.push_back({z, y, 1, shape.width});
        }
    }
    const Runs volume(shape, std::move(rows));
    constexpr auto count = 64 * 253 * 33;
    bench::measure(state, count, [&] {
        const auto grid = partition(volume, {64, 64, 8}, {64 * 4 * 5, count});
        return grid.size() == 64 * 4 * 5 && grid.occupied({4094, 252, 32}) &&
               !grid.occupied({0, 0, 0});
    });
}

BENCHMARK(PartitionVolume);

// The independent reference counts occupied blocks in the original dense masks.
// Decoding annotations, constructing Runs and reading the fixture are untimed.
void PartitionCoco(benchmark::State &state) {
    std::ifstream input(std::getenv("DIDPIX_BENCH_MASKS"));
    std::size_t images;
    if (!(input >> images) || images != 5000) {
        state.SkipWithError("Missing mask collection");
        return;
    }
    std::vector<std::pair<Runs, std::size_t>> masks;
    for (std::size_t i = 0; i < images; ++i) {
        Shape shape{};
        std::size_t count, expected;
        if (!(input >> shape.width >> shape.height >> count >> expected) || count > cells(shape) ||
            !shape.width || !shape.height) {
            state.SkipWithError("Invalid mask header");
            return;
        }
        std::vector<Run> rows;
        rows.reserve(count);
        for (std::size_t j = 0; j < count; ++j) {
            Run r{};
            if (!(input >> r.y >> r.x0 >> r.x1)) {
                state.SkipWithError("Truncated mask rows");
                return;
            }
            rows.push_back(r);
        }
        try {
            masks.emplace_back(Runs(shape, std::move(rows)), expected);
        } catch (const std::invalid_argument &) {
            state.SkipWithError("Invalid foreground intervals");
            return;
        }
    }
    bench::measure(state, static_cast<std::int64_t>(masks.size()), [&] {
        for (const auto &[data, expected] : masks) {
            const auto tiles = partition(data, {128, 128}, {SIZE_MAX, SIZE_MAX});
            if (tiles.size() != expected) {
                return false;
            }
        }
        return true;
    });
}

[[maybe_unused]] const auto coco =
    std::getenv("DIDPIX_BENCH_MASKS") ? benchmark::RegisterBenchmark("PartitionCoco", PartitionCoco)
                                      : nullptr;
} // namespace
} // namespace didpix::mask
