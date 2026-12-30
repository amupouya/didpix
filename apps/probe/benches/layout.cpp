#include "check.hpp"
#include <didpix/apps/probe/layout.hpp>

namespace didpix::apps::probe {
namespace {
void SelectBatchImages(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<std::byte> bytes(n * 3 * 8 * 8);
    Capture c{{bytes, tensor::DType::u8, tensor::Layout({n, 3, 8, 8})}, Site::input};
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            auto v = image(c, Axes::nchw, i);
            if (v.storage().data() != bytes.data() ||
                v.at(std::array<size_t, 3>{0, 0, 2}).data() != bytes.data() + (3 * i + 2) * 64) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(SelectBatchImages)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::probe
