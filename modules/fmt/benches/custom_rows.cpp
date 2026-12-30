#include "check.hpp"
#include <didpix/fmt/custom.hpp>

namespace didpix::fmt::custom {
namespace {
void JoinSampleKeys(benchmark::State &state) {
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
    auto rows = read(reader, m);
    bench::measure(state, n, [&] {
        auto links = join(rows, m, "id", rows, m, "id");
        return links.size() == n && links.back() == n - 1 && links.front() == 0;
    });
}

BENCHMARK(JoinSampleKeys)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::fmt::custom
