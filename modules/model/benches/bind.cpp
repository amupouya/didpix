#include "check.hpp"
#include <didpix/model/bind.hpp>

namespace didpix::model {
namespace {
// Multiple named inputs may refer to the same read-only frame. Only
// caller-provided output storage needs overlap protection.
template <bool supplied>
void PrepareRequests(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const auto width = static_cast<unsigned>(state.range(1));
    const auto type = tensor::DType::f32;
    const std::vector<Dim> dims{{1, 32, "batch"}, Dim::fixed(3), Dim::fixed(32), Dim::fixed(32)};
    tensor::Tensor frame(type, {8, 3, 32, 32}, 98304), destination(type, {8, 3, 32, 32}, 98304);
    std::vector<Port> ports;
    std::vector<Input> inputs;
    for (unsigned i = 0; i < width; ++i) {
        auto name = "camera" + std::to_string(i);
        ports.push_back({name, type, dims});
        inputs.push_back({name, frame.read()});
    }
    const Signature sig(std::move(ports), {{"rgb", type, dims}});
    std::vector<Output> outputs;
    if constexpr (supplied) {
        outputs.push_back({"rgb", {}, destination.write()});
    }
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            const auto plan = prepare(sig, inputs, outputs);
            if (plan.input_bytes != width * 98304 || plan.output_bytes != 98304 ||
                plan.owned_bytes != (supplied ? 0u : 98304u)) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK_TEMPLATE(PrepareRequests, false)->Args({65536, 1})->Args({4096, 32});
BENCHMARK_TEMPLATE(PrepareRequests, true)->Args({65536, 1})->Args({4096, 32});
} // namespace
} // namespace didpix::model
