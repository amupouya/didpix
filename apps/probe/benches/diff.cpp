#include "check.hpp"
#include <didpix/apps/probe/diff.hpp>

namespace didpix::apps::probe {
namespace {
void DiffProbe(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<float> a(n), b(n);
    b.back() = 1;
    auto capture = [&](auto &v) {
        return Capture{{std::as_bytes(std::span(v)), tensor::DType::f32, tensor::Layout({n})},
                       Site::input};
    };
    auto actual = capture(a), reference = capture(b);
    bench::measure(state, n, [&] {
        auto delta = diff(actual, reference);
        return delta.values && delta.values->first == n - 1 && !delta.extra_divide_255;
    });
}

BENCHMARK(DiffProbe)->Arg(1024)->Arg(65536);
} // namespace
} // namespace didpix::apps::probe
