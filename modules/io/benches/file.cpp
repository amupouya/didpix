#include "check.hpp"
#include <didpix/io/file.hpp>
#include "scratch.hpp"

namespace didpix::io {
namespace {
void ReadAt(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    bench::Scratch scratch;
    std::vector<std::byte> data(n, std::byte{23}), buffer(n);
    scratch.write(data);
    File input(scratch.path());
    bench::measure(state, n, [&] {
        auto size = input.read_at(0, buffer);
        return size == n && buffer.back() == std::byte{23};
    });
}

BENCHMARK(ReadAt)->Arg(512)->Arg(1048576);
} // namespace
} // namespace didpix::io
