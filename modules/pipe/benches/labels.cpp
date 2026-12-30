#include "check.hpp"
#include <didpix/pipe/labels.hpp>

namespace didpix::pipe {
namespace {
void ClipObjectLabels(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<ann::Attachment> shapes;
    for (unsigned i = 0; i < n; ++i) {
        shapes.push_back({i + 1, {i + 1, 3}, 4, {7}, geo::XYXY{25, 0, 35, 10}});
    }
    std::vector<Label> input;
    for (auto &shape : shapes) {
        input.push_back({{5, 3}, shape, 2});
    }
    auto map = crop_map({100, 120}, {30, 120}, 0, 0);
    bench::measure(state, n, [&] {
        auto out = labels(input, map);
        return out.size() == n && out.back().evidence.visibility == .5;
    });
}

BENCHMARK(ClipObjectLabels)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::pipe
