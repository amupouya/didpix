#include "check.hpp"
#include <didpix/predict/detect.hpp>

namespace didpix::predict {
namespace {
void DecodeCandidates(benchmark::State &state) {
    const auto n = static_cast<size_t>(state.range(0));
    const bool transposed = state.range(1);
    constexpr size_t classes = 80, fields = classes + 4;
    std::vector<float> values(n * fields, 0);
    for (size_t i = 0; i < n; i += 16) {
        auto put = [&](size_t field, float x) {
            values[transposed ? field * n + i : i * fields + field] = x;
        };
        put(0, .5f);
        put(1, .5f);
        put(2, .5f);
        put(3, .25f);
        put(4 + i % classes, .75f);
    }
    const Classes labels(ann::Schema(1, {{9, "object"}}),
                         std::vector<Channel>(classes, Channel{9, .5}), Activation::probability);
    const Matrix matrix(values, n, fields, transposed);
    const Head head{Format::cxcywh, false, {}, geo::Size2{640, 480}};
    bench::measure(state, n, [&] {
        const auto result = detect(matrix, head, labels);
        if (result.size() != (n + 15) / 16) {
            return false;
        }
        for (size_t j = 0; j < result.size(); ++j) {
            if (result[j].row != 16 * j || result[j].score.channel != (16 * j) % classes ||
                std::get<geo::XYXY>(result[j].box) != geo::XYXY{160, 180, 480, 300}) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(DecodeCandidates)->Args({8400, 1})->Args({134400, 1})->Args({134400, 0});
} // namespace
} // namespace didpix::predict
