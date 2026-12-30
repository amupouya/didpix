#include "check.hpp"
#include <didpix/apps/probe/report.hpp>

namespace didpix::apps::probe {
namespace {
void DiagnoseAmbiguousChannels(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<std::byte> data(n * n * 3);
    for (size_t i = 0; i < data.size(); ++i) {
        data[i] = std::byte((i / 3) % 256);
    }
    tensor::View v(data, tensor::DType::u8, tensor::Layout({n, n, 3}));
    bench::measure(state, n * n, [&] {
        auto r = analyze({v, img::Format::rgb}, {v, Site::input});
        return r.evidence == Evidence::ambiguous && r.measured.stats.finite == n * n * 3;
    });
}

BENCHMARK(DiagnoseAmbiguousChannels)->Arg(224)->Arg(640);
} // namespace
} // namespace didpix::apps::probe
