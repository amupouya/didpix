#include "check.hpp"
#include <didpix/apps/converter/verify.hpp>
#include "dataset.hpp"

namespace didpix::apps::converter {
namespace {
void VerifyYoloLabels(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    auto text = workload::instances(1, n);
    Source src(io::Reader(std::as_bytes(std::span(text))), {10, 7});
    Mapping map({3, 1}, {11, 91});
    auto request = workload::request(1);
    Plan plan(detect(src, map, request));
    std::string labels;
    for (unsigned i = 0; i < n; ++i) {
        labels += "1 0.5 0.5 0.2 0.5\n";
    }
    Artifact file{plan.preview().identity(), io::Reader(std::as_bytes(std::span(labels)))};
    bench::measure(state, n, [&] { return verify(plan, map, file).passed(); });
}

BENCHMARK(VerifyYoloLabels)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::converter
