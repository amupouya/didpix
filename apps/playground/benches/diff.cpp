#include "check.hpp"
#include <didpix/apps/playground/diff.hpp>

namespace didpix::apps::playground {
namespace {
void CompareROI(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<std::byte> bytes(n * n, std::byte{11});
    Original original{
        {}, img::View({bytes, img::DType::u8, tensor::Layout({n, n})}, img::Format::gray)};
    Recipe recipe({}, {{1, Effect{pipe::Blur{3}}}});
    Preview roi(recipe, original, {0, 0, n / 2, n / 2});
    bench::measure(state, n * n, [&] {
        auto difference = diff(roi, original);
        return difference.peak == 0 && difference.pixels.size() == n * n / 4;
    });
}

BENCHMARK(CompareROI)->Arg(32)->Arg(256);
} // namespace
} // namespace didpix::apps::playground
