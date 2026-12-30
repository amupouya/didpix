#include "check.hpp"
#include <didpix/fmt/voc.hpp>

namespace didpix::fmt::voc {
namespace {
void ParseSplitLabels(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::string text;
    for (unsigned i = 0; i < n; ++i) {
        text += std::to_string(i) + " +1\n";
    }
    io::Reader reader(std::as_bytes(std::span(text)));
    bench::measure(state, n, [&] {
        auto rows = members(reader, true);
        return rows.size() == n && rows.back().label == Label::positive;
    });
}

BENCHMARK(ParseSplitLabels)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::fmt::voc
