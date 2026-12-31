#include "check.hpp"
#include <didpix/predict/run.hpp>
#include <array>
#include <filesystem>

namespace didpix::predict {
namespace {
template <bool reuse>
void measure_prepared(benchmark::State &state) {
    const auto n = static_cast<size_t>(state.range(0));
    const auto backend = model::onnx_cpu();
    if (!backend) {
        state.SkipWithError("ONNX Runtime CPU support is required");
        return;
    }
    const auto path =
        std::filesystem::path(__FILE__).parent_path().parent_path() / "tests/models/pixels.onnx";
    const model::Artifact file{io::Reader{io::File{path}}};
    const model::Graph graph(file);
    model::Session session(*backend, graph, file, {{"boxes", "detections"}});
    Recipe recipe{graph.digest(),
                  {"pixels", "image", "NHWC"},
                  {"boxes", "detections", "BNF"},
                  img::Format::rgb,
                  {2, 1},
                  {img::Axes::hwc, {{0}, {1, .5f}, {2}}},
                  {"boxes", "detections", {Format::xyxy, true}},
                  {{7, .25}},
                  Activation::probability};
    const Worker worker(session, recipe, ann::Schema(1, {{7, "cat"}}));
    const std::array<uint8_t, 6> bytes{0, 0, 2, 1, 1, 0};
    const img::View image{
        {std::as_bytes(std::span(bytes)), tensor::DType::u8, tensor::Layout({1, 2, 3})},
        img::Format::rgb};
    std::vector<Request> requests;
    for (size_t i = 0; i < 32; ++i) {
        requests.push_back({i + 1, {i + 1, 9}, image});
    }
    Workspace workspace;
    auto dispatch = [&] {
        if constexpr (reuse) {
            return run_with(workspace, worker, requests);
        } else {
            return run(worker, requests);
        }
    };
    bench::measure(state, n * requests.size(), [&] {
        auto before = session.history().inferences;
        for (size_t i = 0; i < n; ++i) {
            auto out = dispatch();
            if (out.images.size() != 32 || out.images.back().regions.size() != 1 ||
                out.images.back().regions.front().bounds != geo::XYXY{0, 0, 2, 1} ||
                out.images.back().regions.front().score.value != .5) {
                return false;
            }
        }
        return session.history().inferences == before + n;
    });
}

void RunPrepared(benchmark::State &state) {
    measure_prepared<false>(state);
}

void DispatchPrepared(benchmark::State &state) {
    measure_prepared<true>(state);
}

BENCHMARK(DispatchPrepared)->Arg(256)->Arg(2048)->UseRealTime();
BENCHMARK(RunPrepared)->Arg(256)->Arg(2048)->UseRealTime();
} // namespace
} // namespace didpix::predict
