#include "check.hpp"
#include <didpix/apps/annotator/gallery.hpp>

namespace didpix::apps::annotator {
namespace {
void FilterArea(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Item> items(n);
    for (unsigned i = 0; i < n; ++i) {
        items[i].area = i % 64;
    }
    bench::measure(state, n, [&] {
        auto rows = gallery(items, {.min_area = 32});
        return rows.size() == n / 2 && rows.front() == 32 && rows.back() == n - 1;
    });
}

BENCHMARK(FilterArea)->Arg(64)->Arg(4096);
} // namespace
} // namespace didpix::apps::annotator
