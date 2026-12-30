#include "check.hpp"
#include <didpix/apps/explorer/search.hpp>
#include <didpix/media/image.hpp>

namespace didpix::apps::explorer {
namespace {
void IndexMultilabelGallery(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    data::Document doc{{1, 1}, 2};
    data::Label labels[]{{{1, {3, 1}}, 5}, {{1, {6, 1}}, 5}, {{1, {3, 1}}, 7}};
    std::vector<data::Sample> rows;
    for (unsigned i = 0; i < n; ++i) {
        rows.push_back({.ref = {{1, i}, 1},
                        .documents = {&doc, 1},
                        .labels = labels,
                        .labels_complete = true});
    }
    auto p = page(data::Snapshot({{1, 1}}, rows), {}, n, {}, {});
    bench::measure(state, n, [&] {
        auto r = gallery(p, {});
        return r.objects.items().size() == 2 * n && r.distribution.occurrences == 3 * n;
    });
}

BENCHMARK(IndexMultilabelGallery)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::explorer
