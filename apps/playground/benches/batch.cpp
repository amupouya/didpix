#include "check.hpp"
#include <didpix/apps/playground/batch.hpp>

namespace didpix::apps::playground {
namespace {
void CropBatch(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<std::byte> bytes(256 * 256, std::byte{17});
    img::View image({bytes, img::DType::u8, tensor::Layout({256, 256})}, img::Format::gray);
    std::vector<Original> rows;
    for (unsigned i = 1; i <= n; ++i) {
        rows.push_back({{{4, i}, 1}, image});
    }
    Recipe r({}, {{1, Warp{pipe::Crop{8, 8}, 224, 224}}});
    bench::measure(state, n, [&] {
        size_t ok = 0;
        auto s = batch(r, rows, [&](const Item &item) {
            if (item.result && item.result->image().row(0)[0] == std::byte{17}) {
                ++ok;
            }
        });
        return s.completed == n && ok == n;
    });
}

BENCHMARK(CropBatch)->Arg(256)->Arg(4096);
} // namespace
} // namespace didpix::apps::playground
