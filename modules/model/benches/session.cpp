#include "check.hpp"
#include <didpix/model/session.hpp>
#include "affine.hpp"

namespace didpix::model {
namespace {
void ReuseCpuSession(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const auto source = fixture::affine();
    Session session(fixture::backend(false), Graph(source), source, fixture::roles);
    const fixture::Rows data(8);
    const tensor::View inputs[]{data.x(), data.bias()};
    tensor::Tensor output(tensor::DType::f32, {8, 2}, 64);
    const Destination outputs[]{{0, output.write()}};
    bench::measure(state, n, [&] {
        const auto first = session.history().inferences;
        for (unsigned i = 0; i < n; ++i) {
            const auto cold = session.dispatch(inputs, outputs, Phase::inference);
            if (cold != (first + i == 0)) {
                return false;
            }
        }
        return session.history().inferences == first + n &&
               fixture::check(outputs[0].value.flat(), 0, 8);
    });
}

BENCHMARK(ReuseCpuSession)->Arg(1024)->Arg(32768)->UseRealTime();
} // namespace
} // namespace didpix::model
