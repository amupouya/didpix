#include "check.hpp"
#include <didpix/apps/probe/check.hpp>

namespace didpix::apps::probe {
namespace {
void VerifyHeldInput(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<float> bytes(n);
    for (unsigned i = 0; i < n; ++i) {
        bytes[i] = float(i % 256);
    }
    tensor::View v(std::as_bytes(std::span(bytes)), tensor::DType::f32, tensor::Layout({n}));
    Capture c{v, Site::input};
    auto p = restore(freeze(v, c, 3, {.absolute = 1e-5}));
    auto changed = bytes;
    changed.back() = 0;
    Capture actual{{std::as_bytes(std::span(changed)), tensor::DType::f32, tensor::Layout({n})},
                   Site::input};
    bench::measure(state, n, [&] { return check(p, 3, v, actual).verdict == Verdict::changed; });
}

BENCHMARK(VerifyHeldInput)->Arg(65536)->Arg(1048576);
} // namespace
} // namespace didpix::apps::probe
