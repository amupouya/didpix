#include "check.hpp"
#include <didpix/model/cuda.hpp>
#include "affine.hpp"

namespace didpix::model {
namespace {
void ResidentAffine(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const auto source = fixture::affine();
    Session session(fixture::backend(true), Graph(source), source, fixture::roles);
    const fixture::Rows data(n);
    tensor::CudaPool pool(0, 16 * n + 8);
    const auto type = tensor::DType::f32;
    auto x = pool.allocate(type, {n, 2});
    auto bias = pool.allocate(type, {2});
    auto y = pool.allocate(type, {n, 2});
    (void)x.upload(data.x());
    (void)bias.upload(data.bias());
    const Resident inputs[]{{"x", x}, {"bias", bias}}, outputs[]{{"y", y}};
    bench::measure(state, n, [&] {
        (void)run_device(session, inputs, outputs);
        return session.identity().cuda.has_value();
    });
    // Check the device output after the timed loop so no download is charged.
    tensor::Tensor host(type, {n, 2}, 8 * n);
    (void)y.download(host.write());
    if (!fixture::check(host.read().flat(), 0, n)) {
        state.SkipWithError("Wrong resident result");
    }
}

BENCHMARK(ResidentAffine)->Arg(65536)->Arg(1048576)->UseRealTime();
} // namespace
} // namespace didpix::model
