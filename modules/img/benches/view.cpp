#include "check.hpp"
#include <didpix/img/view.hpp>

namespace didpix::img {
namespace {
void BorrowCrops(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    tensor::Tensor input(DType::u8, {2048, 2048}, 4194304);
    View src(input.read(), Format::gray);
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            auto crop = src.roi(i % 1024, i % 512, 512, 512);
            if (crop.row(0).data() != src.row(i % 512).data() + i % 1024) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(BorrowCrops)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::img
