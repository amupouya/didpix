#include "check.hpp"
#include <didpix/fmt/record.hpp>

namespace didpix::fmt::record {
namespace {
void ScanTfRecords(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<std::byte> file, body(256);
    Writer writer([&](Bytes b) { file.insert(file.end(), b.begin(), b.end()); });
    for (unsigned i = 0; i < n; ++i) {
        writer.add(body);
    }
    (void)writer.finish();
    bench::measure(state, n, [&] {
        auto result = scan(io::Reader(file));
        return result.records == n;
    });
}

BENCHMARK(ScanTfRecords)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::fmt::record
