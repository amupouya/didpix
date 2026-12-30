#include "check.hpp"
#include <didpix/apps/inspector/parity.hpp>

namespace didpix::apps::inspector {
namespace {
void LocateLastMismatch(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<float> reference(n, 2), actual(reference);
    actual.back() = 3;
    auto view = [&](const auto &v) {
        return tensor::View(std::as_bytes(std::span(v)), tensor::DType::f32, tensor::Layout({n}));
    };
    const model::Input a[]{{"scores", view(actual)}}, b[]{{"scores", view(reference)}};
    bench::measure(state, n, [&] {
        const auto result = parity({{}, a}, {{}, b});
        return result.first == Stage::output && result.rows[0].values->mismatches == 1 &&
               result.rows[0].values->first == n - 1;
    });
}

BENCHMARK(LocateLastMismatch)->Arg(65536)->Arg(2097152);
} // namespace
} // namespace didpix::apps::inspector
