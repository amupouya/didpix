#include "check.hpp"
#include <didpix/eval/segment.hpp>

namespace didpix::eval {
namespace {
void SegmentRows(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<mask::Run> a, b;
    for (unsigned i = 0; i < n; ++i) {
        a.push_back({0, i, 0, 3});
        b.push_back({0, i, 1, 4});
    }
    mask::Runs left({5, n, 1}, a), right({5, n, 1}, b);
    bench::measure(state, n, [&] {
        auto r = segment(left, right);
        return r.counts == Counts{2 * n, n, n};
    });
}

BENCHMARK(SegmentRows)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::eval
