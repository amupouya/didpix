#include "check.hpp"
#include <didpix/media/meta.hpp>

namespace didpix::media {
namespace {
void ParseExifOrientation(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    using namespace std::literals;
    auto bytes = "II*\0\x08\0\0\0\1\0\x12\1\3\0\1\0\0\0\6\0\0\0"sv;
    io::Reader reader(std::as_bytes(std::span(bytes)));
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            if (orientation(reader) != 6) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ParseExifOrientation)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::media
