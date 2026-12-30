#include "check.hpp"
#include <didpix/apps/explorer/preview.hpp>
#include "png.hpp"

namespace didpix::apps::explorer {
namespace {
void PreviewPng(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    bench::Png png(n);
    auto source = png.reader(state.range(1));
    data::Slot slots[]{
        {.role = 1, .state = data::Availability::available, .asset = data::Version{8, 2}}};
    data::Sample rows[]{{.ref = {{1, 4}, 1}, .slots = slots}};
    auto first = page(data::Snapshot({{1, 1}}, rows), {}, 1);
    Open open = [&](const Source &) { return std::optional{source}; };
    bench::measure(state, n * n, [&] {
        auto image = preview(first, 0, {1}, open);
        return image && image->metadata.format == media::Format::png &&
               image->pixels().cols() == int(n);
    });
}

BENCHMARK(PreviewPng)->ArgsProduct({{32, 512}, {0, 1}});
} // namespace
} // namespace didpix::apps::explorer
