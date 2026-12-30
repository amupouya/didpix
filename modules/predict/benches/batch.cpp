#include "check.hpp"
#include <didpix/predict/batch.hpp>
#include <array>

namespace didpix::predict {
namespace {
void BorrowDetections(benchmark::State &state) {
    const auto n = static_cast<size_t>(state.range(0));
    constexpr size_t rows = 256;
    std::vector<float> values(n * rows * 6);
    std::vector<uint64_t> ids(n);
    for (size_t i = 0; i < n; ++i) {
        ids[i] = i + 42;
        const auto offset = i * rows * 6;
        values[offset + 2] = 20;
        values[offset + 3] = 12;
        values[offset + 4] = .75f;
    }
    const tensor::View view(std::as_bytes(std::span(values)), tensor::DType::f32,
                            tensor::Layout({n, rows, 6}));
    const model::Result result{{{"output", "boxes", view}}, 0,    values.size() * sizeof(float), 0,
                               model::Phase::inference,     false};
    const Classes classes(ann::Schema(1, {{2, "car"}}), {{2, .5}}, Activation::probability);
    const Detector detector{"output", "boxes", {Format::xyxy, true}, false, n, 0};
    bench::measure(state, n * rows, [&] {
        auto images = decode(result, ids, detector, classes);
        if (images.size() != n) {
            return false;
        }
        for (size_t i = 0; i < n; ++i) {
            if (images[i].id != i + 42 || images[i].detections.size() != 1 ||
                images[i].detections.front().score.value != .75) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(BorrowDetections)->Arg(256)->Arg(4096);
} // namespace
} // namespace didpix::predict
