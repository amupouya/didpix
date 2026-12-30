#include "check.hpp"
#include <didpix/predict/local.hpp>
#include <array>

namespace didpix::predict {
namespace {
void ElementLabels(benchmark::State &state) {
    const auto backend = model::onnx_cpu();
    if (!backend) {
        state.SkipWithError("ONNX Runtime CPU support is required");
        return;
    }
    const auto path =
        std::filesystem::path(__FILE__).parent_path().parent_path() / "tests/models/points.onnx";
    model::Artifact file{io::Reader{io::File{path}}};
    model::Graph graph(file);
    model::Session session(*backend, graph, file, {{"out", "classes"}});
    const auto count = size_t(state.range(0));
    const Local task(session, {Task::elements,
                               graph.digest(),
                               {{"in", "points", "PF"}, {count, 2}},
                               {{"out", "classes", "PC"}, {count, 2}}});
    const Classes classes(ann::Schema(1, {{7, "cat"}, {9, "dog"}}), {{7}, {9}},
                          Activation::probability);
    std::vector<float> values(2 * count, .25f);
    std::vector<uint64_t> ids(count);
    for (size_t i = 0; i < count; ++i) {
        ids[i] = count - i;
        values[2 * i + i % 2] = .75f;
    }
    const tensor::View features(std::as_bytes(std::span(values)), tensor::DType::f32,
                                tensor::Layout({count, 2}));
    bench::measure(state, count, [&] {
        auto before = session.history().inferences;
        auto out = task.elements(features, ids, classes);
        return session.history().inferences == before + 1 && out.size() == count &&
               out.front().id == count && out.front().score.label == 7 && out.back().id == 1 &&
               out.back().score.label == 9;
    });
}

BENCHMARK(ElementLabels)->Arg(10000)->Arg(1000000)->UseRealTime();
} // namespace
} // namespace didpix::predict
