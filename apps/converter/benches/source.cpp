#include "check.hpp"
#include <didpix/apps/converter/source.hpp>
#include "dataset.hpp"

namespace didpix::apps::converter {
namespace {
void IndexCocoImages(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    auto text = workload::instances(n, 1);
    io::Reader reader(std::as_bytes(std::span(text)));
    bench::measure(state, n, [&] {
        Source source(reader, {10, 7});
        return source.size() == n && source.rows(n).size() == 1;
    });
}

BENCHMARK(IndexCocoImages)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::converter
