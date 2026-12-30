#include "check.hpp"
#include <didpix/model/backend.hpp>
#include "affine.hpp"

namespace didpix::model {
namespace {
void ExecuteCudaKernel(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const auto source = fixture::affine();
    const auto kernel = fixture::backend(true).compile(Graph(source), source, fixture::roles);
    const fixture::Rows data(n);
    const tensor::View inputs[]{data.x(), data.bias()};
    tensor::Tensor output(tensor::DType::f32, {n, 2}, 8 * n);
    const Destination outputs[]{{0, output.write()}};
    bench::measure(state, n, [&] {
        kernel->execute(inputs, outputs, {});
        return fixture::check(outputs[0].value.flat(), 0, n);
    });
}

BENCHMARK(ExecuteCudaKernel)->Arg(65536)->Arg(1048576)->UseRealTime();
} // namespace
} // namespace didpix::model
