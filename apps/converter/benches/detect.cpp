#include "check.hpp"
#include <didpix/apps/converter/detect.hpp>
#include "dataset.hpp"

namespace didpix::apps::converter {
namespace {
void PrepareCocoBoxes(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    auto text = workload::instances(1, n);
    Source src(io::Reader(std::as_bytes(std::span(text))), {10, 7});
    Mapping map({3, 1}, {11, 91});
    auto request = workload::request(1);
    bench::measure(state, n, [&] {
        auto out = detect(src, map, request);
        return out.boxes().size() == n && out.boxes().back() == geo::XYXY{40, 20, 60, 60};
    });
}

BENCHMARK(PrepareCocoBoxes)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::converter
