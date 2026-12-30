#include "check.hpp"
#include <didpix/media/encoded.hpp>

namespace didpix::media {
namespace {
void ProbeOffsetPng(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    using namespace std::literals;
    auto bytes = "XX\x89PNG\r\n\x1a\n"sv;
    io::Reader reader(std::as_bytes(std::span(bytes)));
    reader.seek(2);
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            if (probe(reader) != Format::png) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ProbeOffsetPng)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::media
