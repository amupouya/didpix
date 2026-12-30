#include "check.hpp"
#include <didpix/predict/classify.hpp>
#include <numeric>

namespace didpix::predict {
namespace {
void ClassifyPoints(benchmark::State &state) {
    const auto n = static_cast<size_t>(state.range(0));
    const bool transposed = state.range(1);
    constexpr size_t width = 16;
    std::vector<float> values(n * width, 0);
    std::vector<uint64_t> ids(n);
    std::iota(ids.begin(), ids.end(), uint64_t{73});
    for (size_t i = 0; i < n; ++i) {
        const auto channel = i % width;
        values[transposed ? channel * n + i : i * width + channel] = 1;
    }
    const Classes classes(ann::Schema(1, {{2, "point"}}),
                          std::vector<Channel>(width, Channel{2, .5}), Activation::probability);
    const Matrix matrix(values, n, width, transposed);
    bench::measure(state, n, [&] {
        const auto labels = classify(matrix, ids, classes);
        if (labels.size() != n) {
            return false;
        }
        for (size_t i = 0; i < n; ++i) {
            if (labels[i].id != i + 73 || labels[i].score.channel != i % width ||
                labels[i].score.value != 1) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ClassifyPoints)->Args({262144, 0})->Args({262144, 1})->Args({1048576, 0});
} // namespace
} // namespace didpix::predict
