#include "check.hpp"
#include <didpix/ann/coverage.hpp>

namespace didpix::ann {
namespace {
void RejectImplicitNegatives(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Schema schema(1, {{1, "bird"}});
    Coverage c{{0}, Examination::partial, LabelFile::missing};
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            if (assess(c, schema, {}, true).eligible()) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(RejectImplicitNegatives)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::ann
