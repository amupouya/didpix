#include "check.hpp"
#include <didpix/model/backend.hpp>

namespace didpix::model {
namespace {
void ProbeAbsentAccelerator(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            if (onnx_cuda()) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ProbeAbsentAccelerator)->Arg(65536)->Arg(524288);
} // namespace
} // namespace didpix::model
