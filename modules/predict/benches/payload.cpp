#include "check.hpp"
#include <didpix/predict/payload.hpp>

namespace didpix::predict {
namespace {
void RetainSparseMask(benchmark::State &state) {
    const auto n = uint32_t(state.range(0));
    const Classes classes(ann::Schema(1, {{7, "cat"}}), {{7}}, Activation::probability);
    const ann::Context context{42, 3, 5, 1, 6, 7, 8, 9};
    const mask::Shape size{8192, n};
    std::vector<mask::Run> spans;
    for (uint32_t i = 0; i < n; ++i) {
        spans.push_back({0, i, 10, 8100});
    }
    Observation input{1,
                      2,
                      {3, 0},
                      ann::Subject::region,
                      {{7, .75, 0}},
                      {{3}, size},
                      {{4, {3, 0}, 0, {3}, ann::Region{mask::Runs(size, std::move(spans))}}}};
    bench::measure(state, n, [&] {
        Payload out(context, context, classes, input);
        const auto &g = out.record().shapes.at(0).get().geometry;
        return std::get<ann::Region>(g).cells.spans().size() == n &&
               out.record().object.layer == ann::Layer::suggestion;
    });
}

BENCHMARK(RetainSparseMask)->Arg(8192)->Arg(131072);
} // namespace
} // namespace didpix::predict
