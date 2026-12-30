#include "check.hpp"
#include <cmath>
#include <didpix/apps/probe/capture.hpp>

namespace didpix::apps::probe {
namespace {
void InspectNpyInput(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<float> bytes(n);
    for (unsigned i = 0; i < n; ++i) {
        bytes[i] = float(i % 256);
    }
    tensor::View v(std::as_bytes(std::span(bytes)), tensor::DType::f32, tensor::Layout({n}));
    auto file = media::encode_npy(v);
    bench::measure(state, n, [&] {
        auto t = load(file, Site::input);
        auto r = inspect({t.read(), Site::input});
        return r.stats.mean && std::abs(*r.stats.mean - 127.5L) < 1e-10L && r.stats.finite == n;
    });
}

BENCHMARK(InspectNpyInput)->Arg(65536)->Arg(1048576);
} // namespace
} // namespace didpix::apps::probe
