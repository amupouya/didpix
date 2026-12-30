#include "check.hpp"
#include <didpix/apps/playground/run.hpp>

namespace didpix::apps::playground {
namespace {
void ThresholdImage(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<std::byte> bytes(n * n);
    for (size_t i = 0; i < bytes.size(); ++i) {
        bytes[i] = std::byte(i % 256);
    }
    img::View image({bytes, img::DType::u8, tensor::Layout({n, n})}, img::Format::gray);
    Original o{{{1, 2}, 5}, image};
    Recipe r({1, 1}, {{1, Effect{pipe::Threshold{img::Threshold::fixed, 20}}}});
    Plan plan(r, describe(image));
    bench::measure(state, n * n, [&] {
        auto out = run(plan, o);
        auto row = out.image().row(n - 1);
        return row[20] == std::byte{0} && row[21] == std::byte{255};
    });
}

BENCHMARK(ThresholdImage)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::apps::playground
