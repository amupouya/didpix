#include "check.hpp"
#include <didpix/apps/playground/export.hpp>

namespace didpix::apps::playground {
namespace {
void ExportOpenCvChain(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Step> steps;
    for (unsigned i = 1; i <= n; ++i) {
        steps.push_back({i, Effect{pipe::Blur{3}}});
    }
    Recipe r({1, 1}, std::move(steps), n);
    Plan p(r, {640, 480, img::Format::gray});
    bench::measure(state, n, [&] {
        auto code = export_code(p);
        return code.unsupported.empty() && code.python.size() > n;
    });
}

BENCHMARK(ExportOpenCvChain)->Arg(128)->Arg(2048);
} // namespace
} // namespace didpix::apps::playground
