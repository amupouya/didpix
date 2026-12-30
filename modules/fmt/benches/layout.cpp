#include "check.hpp"
#include <didpix/fmt/layout.hpp>

namespace didpix::fmt {
namespace {
void PairSidecarFiles(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Entry> entries;
    for (unsigned i = 0; i < n; ++i) {
        auto stem = std::to_string(i);
        entries.push_back({{2 * i, 1}, "images/" + stem + ".png", 42});
        entries.push_back({{2 * i + 1, 1}, "labels/" + stem + ".txt", 18});
    }
    Layout index(std::move(entries));
    std::string_view suffixes[]{".png"};
    PairRule rule{"images", "labels", suffixes, ".txt"};
    bench::measure(state, n, [&] {
        auto pairs = index.pair(rule);
        return pairs.size() == n && pairs.back().kind == Association::Kind::paired;
    });
}

BENCHMARK(PairSidecarFiles)->Arg(4096)->Arg(32768);
} // namespace
} // namespace didpix::fmt
