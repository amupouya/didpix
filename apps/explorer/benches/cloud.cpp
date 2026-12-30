#include "check.hpp"
#include <didpix/apps/explorer/preview.hpp>

namespace didpix::apps::explorer {
namespace {
void PickVisibleVoxels(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    scene::Attributes attrs({1, 3, 7}, n);
    std::vector<decltype(scene::Point::position)> points;
    std::vector<size_t> visible;
    for (unsigned i = 0; i < n; ++i) {
        points.push_back({i + .1, 0, 0});
        visible.push_back(i);
    }
    scene::Sweep sweep{points, attrs, {{1}, {2}}};
    scene::Preview prepared({&sweep, 1}, {{n, 1, 1}, {}, {1, 1, 1}}, n);
    data::Slot slot{.role = 2,
                    .modality = data::Modality::cloud,
                    .state = data::Availability::available,
                    .source = attrs.source()};
    data::Sample row{.ref = {{1, 8}, 1}, .slots = {&slot, 1}};
    auto link = linked(page(data::Snapshot({{1, 1}}, {&row, 1})), 0);
    bench::measure(state, n, [&] {
        auto out = cloud(link, prepared, visible);
        return out.size() == n && out.back().contributors == 1;
    });
}

BENCHMARK(PickVisibleVoxels)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::explorer
