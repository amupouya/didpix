#include "check.hpp"
#include <didpix/io/reader.hpp>

namespace didpix::io {
namespace {
void ReadWindow(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<std::byte> source(n, std::byte{19}), target(n);
    Reader input(source);
    bench::measure(state, n, [&] {
        auto cursor = input;
        cursor.exact(target);
        benchmark::ClobberMemory();
        return cursor.remaining() == 0 && target.back() == std::byte{19};
    });
}

BENCHMARK(ReadWindow)->Arg(512)->Arg(1048576);
} // namespace
} // namespace didpix::io
