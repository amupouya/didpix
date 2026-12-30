#include "check.hpp"
#include <didpix/fmt/custom.hpp>

namespace didpix::fmt::custom {
namespace {
void ReadExtendedCsv(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Mapping m({"samples",
               {1, 1},
               Format::csv,
               {{"id", "id", Type::text, Role::sample, true, {}, "camera"}}});
    std::string text = "id,flag\n";
    for (unsigned i = 0; i < n; ++i) {
        text += std::to_string(i) + ",ok\n";
    }
    io::Reader reader(std::as_bytes(std::span(text)));
    bench::measure(state, n, [&] {
        auto rows = read(reader, m);
        return rows.size() == n && rows.back().extra.front().second == "ok";
    });
}

BENCHMARK(ReadExtendedCsv)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::fmt::custom
