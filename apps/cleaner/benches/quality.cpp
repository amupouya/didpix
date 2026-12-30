#include "check.hpp"
#include <didpix/apps/cleaner/quality.hpp>

namespace didpix::apps::cleaner {
namespace {
void MeasureRampExposure(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<uint8_t> p(n * n);
    for (size_t i = 0; i < p.size(); ++i) {
        p[i] = i % 256;
    }
    img::View gray({std::as_bytes(std::span(p)), img::DType::u8, tensor::Layout({n, n})},
                   img::Format::gray);
    bench::measure(state, n * n, [&] { return quality(gray).exposure.mean == 127.5; });
}

BENCHMARK(MeasureRampExposure)->Arg(512)->Arg(2048);
} // namespace
} // namespace didpix::apps::cleaner
