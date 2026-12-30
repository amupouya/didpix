#include "check.hpp"
#include <didpix/io/atomic.hpp>
#include "scratch.hpp"

namespace didpix::io {
namespace {
void ReplacePayload(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    bench::Scratch scratch;
    std::vector<std::byte> data(n, std::byte{17});
    scratch.write(data);
    bench::measure(state, n, [&] {
        auto bytes =
            atomic(scratch.path(), n, [&](const Sink &sink) { sink(data); }, Publish::replace);
        return bytes == n;
    });
}

BENCHMARK(ReplacePayload)->Arg(4096)->Arg(65536)->Iterations(5)->UseRealTime();
} // namespace
} // namespace didpix::io
