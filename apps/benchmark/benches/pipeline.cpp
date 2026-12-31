#include "data.hpp"
#include <didpix/apps/benchmark/pipeline.hpp>

namespace {
void PreparedDetector(::benchmark::State &state) {
    using namespace didpix;
    auto cpu = model::onnx_cpu();
    if (!cpu) {
        state.SkipWithError("CPU runtime unavailable");
        return;
    }
    auto path =
        std::filesystem::path(__FILE__).parent_path().parent_path().parent_path().parent_path() /
        "modules/predict/tests/models/pixels.onnx";
    model::Artifact file{io::Reader{io::File{path}}};
    model::Graph graph(file);
    model::Session session(*cpu, graph, file, {{"boxes", "detections"}});
    predict::Recipe recipe{graph.digest(),
                           {"pixels", "image", "NHWC"},
                           {"boxes", "detections", "BNF"},
                           img::Format::rgb,
                           {2, 1},
                           {img::Axes::hwc, {{0}, {1, .5f}, {2}}},
                           {"boxes", "detections", {predict::Format::xyxy, true}},
                           {{7, .25}},
                           predict::Activation::probability};
    ann::Schema schema{1, {{7, "cat"}}};
    predict::Worker w(session, recipe, schema);
    std::array<uint8_t, 6> bytes{0, 0, 2, 1, 1, 0};
    img::View image{{std::as_bytes(std::span(bytes)), tensor::DType::u8, tensor::Layout({1, 2, 3})},
                    img::Format::rgb};
    auto data = inputs(1024);
    std::vector<predict::Request> batch;
    for (auto &s : data.samples) {
        batch.push_back({s.id, {10, 9}, image});
    }
    bm::Now clock = []() {
        return std::chrono::duration_cast<std::chrono::nanoseconds>(
                   std::chrono::steady_clock::now().time_since_epoch())
            .count();
    };
    std::vector<bm::Receipt> receipts;
    bench::measure(state, batch.size(), [&] {
        bm::Trace t;
        auto y =
            bm::pipeline(w, {data.samples, 0, bm::Phase::steady, {}, clock, clock(), t, receipts},
                         batch, {.items = batch.size()});
        return y.images.size() == batch.size() && y.images.back().id == 1024;
    });
}

BENCHMARK(PreparedDetector);
} // namespace
