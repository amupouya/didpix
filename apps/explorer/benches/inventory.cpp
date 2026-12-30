#include "check.hpp"
#include <didpix/apps/explorer/inventory.hpp>

namespace didpix::apps::explorer {
namespace {
void PairInventory(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::string_view suffixes[]{".jpg"};
    fmt::PairRule rules[]{{"images", "labels", suffixes, ".txt"}};
    std::vector<fmt::Entry> entries;
    for (unsigned i = 0; i < n; ++i) {
        auto stem = std::to_string(i);
        entries.push_back({{2 * i, 1}, "images/" + stem + ".jpg", 42});
        entries.push_back({{2 * i + 1, 1}, "labels/" + stem + ".txt", 18});
    }
    fmt::Layout files(std::move(entries));
    bench::measure(state, n, [&] {
        auto options = layouts(files, rules);
        return options.size() == 1 && options.front().paired == n;
    });
}

BENCHMARK(PairInventory)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::explorer
