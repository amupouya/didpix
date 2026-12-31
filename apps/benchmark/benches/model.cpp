#include "data.hpp"
#include <cstring>
#include <didpix/apps/benchmark/model.hpp>

namespace {
void PreparedAffine(::benchmark::State &state) {
    using namespace didpix;
    auto cpu = model::onnx_cpu();
    if (!cpu) {
        state.SkipWithError("CPU runtime unavailable");
        return;
    }
    auto path =
        std::filesystem::path(__FILE__).parent_path().parent_path().parent_path().parent_path() /
        "modules/model/tests/models/affine.onnx";
    model::Artifact file{io::Reader{io::File{path}}};
    model::Session session(*cpu, model::Graph(file), file,
                           {{"y", "response"}, {"positive", "raw"}});
    auto data = inputs(8192);
    std::vector<float> x(16384, 3), bias{2, 1};
    auto view = [](auto &v, tensor::Shape shape) {
        return tensor::View(std::as_bytes(std::span(v)), tensor::DType::f32, tensor::Layout(shape));
    };
    std::array feed{model::Input{"x", view(x, {8192, 2})}, model::Input{"bias", view(bias, {2})}};
    bm::Now clock = []() { return std::chrono::steady_clock::now().time_since_epoch().count(); };
    std::vector<bm::Receipt> receipts;
    bench::measure(state, 8192, [&] {
        bm::Trace t;
        auto y = bm::dispatch(session,
                              {data.samples, 0, bm::Phase::steady, {}, clock, clock(), t, receipts},
                              {feed, {}});
        float value;
        auto bytes = y.outputs[0].read().flat();
        std::memcpy(&value, bytes.data(), sizeof(value));
        return value == 8 && y.output_bytes == 131072;
    });
}

BENCHMARK(PreparedAffine);
} // namespace
