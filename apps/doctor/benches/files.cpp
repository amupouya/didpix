#include "check.hpp"
#include <didpix/apps/doctor/files.hpp>
#include "png.hpp"

namespace didpix::apps::doctor {
namespace {
void CheckPng(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    bench::Png png(n);
    auto source = png.reader(state.range(1));
    Asset rows[]{{{{1, 1}, 2}, 0, media::Format::png, data::Extent{n, n}}};
    media::OpenFrame open = [&](size_t) { return std::optional{source}; };
    bench::measure(state, n * n, [&] {
        Report report({1, 1});
        files(report, rows, open);
        return report.findings().empty();
    });
}

BENCHMARK(CheckPng)->ArgsProduct({{32, 512}, {0, 1}});
} // namespace
} // namespace didpix::apps::doctor
