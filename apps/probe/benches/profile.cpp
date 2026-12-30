#include "check.hpp"
#include <didpix/apps/probe/profile.hpp>

namespace didpix::apps::probe {
namespace {
void RestoreCalibrationProfile(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<float> bytes(n);
    for (unsigned i = 0; i < n; ++i) {
        bytes[i] = float(i % 256);
    }
    tensor::View v(std::as_bytes(std::span(bytes)), tensor::DType::f32, tensor::Layout({n}));
    Capture c{v, Site::input};
    auto archive = freeze(v, c, 9, {.absolute = .01});
    bench::measure(state, n, [&] {
        auto p = restore(archive);
        return p.revision() == 9 && p.reference().flat().size() == n * sizeof(float);
    });
}

BENCHMARK(RestoreCalibrationProfile)->Arg(65536)->Arg(1048576);
} // namespace
} // namespace didpix::apps::probe
