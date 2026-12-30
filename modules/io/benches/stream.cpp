#include "check.hpp"
#include <didpix/io/stream.hpp>

namespace didpix::io {
namespace {
void StreamChunks(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<std::byte> data(n, std::byte{16}), scratch(4096);
    Reader source(data);
    bench::measure(state, n, [&] {
        auto input = source;
        size_t bytes = 0;
        transfer(input, n, scratch, [&](auto chunk) {
            bytes += chunk.size();
            benchmark::DoNotOptimize(chunk.data());
        });
        return bytes == n && input.remaining() == 0;
    });
}

BENCHMARK(StreamChunks)->Arg(4097)->Arg(1048576);
} // namespace
} // namespace didpix::io
