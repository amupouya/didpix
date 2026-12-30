#include "check.hpp"
#include <didpix/fmt/coco.hpp>

namespace didpix::fmt::coco {
namespace {
void WriteCocoInstances(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Dataset d{Task::instances};
    d.images.push_back({0, "frame.png", {640, 480}});
    d.categories.push_back({91, "plate"});
    for (unsigned i = 0; i < n; ++i) {
        d.annotations.push_back({0, 91, i + 1, geo::XYWH{0, 0, 10, 10}, 100});
    }
    Layout images({{{0, 3}, "frame.png", 32}});
    ExportKey key{
        profile(Task::instances).key, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 6}, "source precision"};
    auto out = check(std::move(d), {&images}, key);
    bench::measure(state, n, [&] {
        size_t total = 0;
        auto bytes = out.write(key, [&](auto chunk) {
            benchmark::DoNotOptimize(chunk.data());
            total += chunk.size();
        });
        return total == bytes && bytes > 50 * n;
    });
}

BENCHMARK(WriteCocoInstances)->Arg(4096)->Arg(32768);
} // namespace
} // namespace didpix::fmt::coco
