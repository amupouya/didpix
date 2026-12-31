#include "data.hpp"
#include <didpix/apps/benchmark/model.hpp>
#include <didpix/model/cuda.hpp>

namespace {
void ResidentAffine(::benchmark::State &state) {
    using namespace didpix;
    if (tensor::cuda_devices().empty()) {
        state.SkipWithError("No CUDA device");
        return;
    }
    auto gpu = model::onnx_cuda();
    auto path =
        std::filesystem::path(__FILE__).parent_path().parent_path().parent_path().parent_path() /
        "modules/model/tests/models/affine.onnx";
    model::Artifact file{io::Reader{io::File{path}}};
    model::Session session(*gpu, model::Graph(file), file,
                           {{"y", "response"}, {"positive", "raw"}});
    constexpr size_t n = 65536;
    auto data = inputs(n);
    tensor::CudaPool pool(0, n * 16 + 8);
    auto type = tensor::DType::f32;
    std::array input{model::Resident{"x", pool.allocate(type, {n, 2})},
                     model::Resident{"bias", pool.allocate(type, {2})}};
    std::array output{model::Resident{"y", pool.allocate(type, {n, 2})}};
    std::vector<float> x(n * 2, 3);
    std::array<float, 2> bias{2, 1};
    (void)input[0].value.upload({std::as_bytes(std::span(x)), type, tensor::Layout({n, 2})});
    (void)input[1].value.upload({std::as_bytes(std::span(bias)), type, tensor::Layout({2})});
    bm::Now clock = []() { return std::chrono::steady_clock::now().time_since_epoch().count(); };
    std::vector<bm::Receipt> receipts;
    bench::measure(state, n, [&] {
        bm::Trace t;
        bm::resident(session, {data.samples, 0, bm::Phase::steady, {}, clock, clock(), t, receipts},
                     input, output);
        return t.at(bm::Stage::execute).has_value();
    });
    std::array<float, 2> y{};
    (void)output[0].value.rows(n - 1, 1).download(
        {std::as_writable_bytes(std::span(y)), type, tensor::Layout({1, 2})});
    if (y != std::array<float, 2>{8, -2}) {
        state.SkipWithError("Wrong resident result");
    }
}

BENCHMARK(ResidentAffine)->UseRealTime();
} // namespace
