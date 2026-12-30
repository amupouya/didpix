#include "check.hpp"
#include <didpix/apps/playground/labels.hpp>

namespace didpix::apps::playground {
namespace {
void ClipBoxLabels(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::array<std::byte, 32> bytes{};
    img::View image({bytes, img::DType::u8, tensor::Layout({4, 8})}, img::Format::gray);
    Recipe recipe({1, 1}, {{9, Warp{pipe::Crop{2, 0}, 4, 4}}});
    auto r = run(Plan(recipe, describe(image)), {{{1, 5}, 2}, image});
    // Labels borrow their attachments for the entire run.
    std::vector<ann::Attachment> shapes;
    shapes.reserve(n);
    std::vector<pipe::Label> input;
    input.reserve(n);
    for (unsigned i = 1; i <= n; ++i) {
        shapes.push_back({i, {i, 2}, 1, {5}, geo::XYXY{0, 0, 4, 4}});
        input.push_back({{5, 2}, shapes.back(), 1});
    }
    bench::measure(state, n, [&] {
        auto out = labels(r, input);
        return out.rows.size() == n && out.changes.back().visibility == .5;
    });
}

BENCHMARK(ClipBoxLabels)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::playground
