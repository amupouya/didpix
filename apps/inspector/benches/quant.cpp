#include "check.hpp"
#include <didpix/apps/inspector/quant.hpp>

namespace didpix::apps::inspector {
namespace {
void CheckPerChannelScales(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    model::Report report;
    for (unsigned i = 0; i < n; ++i) {
        report.quantization.push_back({i, "activation", "scale", "offset", 1,
                                       std::vector<double>(64, .125), std::vector<double>(64, 12)});
    }
    report.quantization.back().scales.back() = 0;
    bench::measure(state, 64 * n, [&] {
        const auto result = quant(report);
        return result.size() == n && result[0].state == QuantState::known &&
               result.back().state == QuantState::invalid;
    });
}

BENCHMARK(CheckPerChannelScales)->Arg(1024)->Arg(32768);
} // namespace
} // namespace didpix::apps::inspector
