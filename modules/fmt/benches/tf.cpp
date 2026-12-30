#include "check.hpp"
#include <didpix/fmt/tf.hpp>

namespace didpix::fmt::tf {
namespace {
void ParseTensorFlowExample(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    constexpr uint8_t bytes[] = {0x0a, 0x0e, 0x0a, 0x0c, 0x0a, 0x01, 0x61, 0x12,
                                 0x07, 0x1a, 0x05, 0x0a, 0x03, 0x01, 0xac, 0x02};
    auto data = std::as_bytes(std::span(bytes));
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            auto e = read(data, Kind::example);
            if (std::get<Integers>(e.context.at("a")).at(1) != 300) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ParseTensorFlowExample)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::fmt::tf
