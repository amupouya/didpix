#include "check.hpp"
#include <didpix/apps/inspector/adapter.hpp>

namespace didpix::apps::inspector {
namespace {
void MapOutputNames(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<model::Port> outputs;
    std::vector<Meaning> meanings;
    for (unsigned i = 0; i < n; ++i) {
        const auto name = "scores" + std::to_string(i);
        outputs.push_back(
            {name, tensor::DType::f32, std::vector<model::Dim>{{}, model::Dim::fixed(80)}});
        meanings.push_back({name, "scores", "NC", tensor::DType::f32});
    }
    const model::Signature signature({}, std::move(outputs));
    bench::measure(state, n, [&] {
        const auto mapped = adapter(signature, meanings);
        return mapped.complete() && mapped.roles.size() == n && mapped.axes.at("scores0") == "NC";
    });
}

BENCHMARK(MapOutputNames)->Arg(1024)->Arg(32768);
} // namespace
} // namespace didpix::apps::inspector
