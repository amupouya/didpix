#include "data.hpp"

namespace {
void IdentifyChangedSidecar(::benchmark::State &state) {
    auto a = bm::test::spec();
    for (int i = 0; i < 1024; ++i) {
        a.sidecars[std::to_string(i)] = "digest";
    }
    auto b = a;
    b.sidecars["999"] = "changed";
    didpix::bench::measure(state, 1024,
                           [&] { return bm::changes(a, b) == std::vector{bm::Axis::model}; });
}

BENCHMARK(IdentifyChangedSidecar);
} // namespace
