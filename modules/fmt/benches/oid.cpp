#include "check.hpp"
#include <didpix/fmt/oid.hpp>

namespace didpix::fmt::oid {
namespace {
void ReadOpenImagesCsv(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::string text = "ImageID,Subset,Title,Author\n";
    for (unsigned i = 0; i < n; ++i) {
        text += std::to_string(i) + ",train,\"Hill, sea\",A\n";
    }
    io::Reader reader(std::as_bytes(std::span(text)));
    bench::measure(state, n, [&] {
        auto t = read(reader, {Kind::images});
        return t.rows.size() == n && t.rows.back()[2] == "Hill, sea";
    });
}

BENCHMARK(ReadOpenImagesCsv)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::fmt::oid
