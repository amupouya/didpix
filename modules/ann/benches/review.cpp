#include "check.hpp"
#include <didpix/ann/review.hpp>

namespace didpix::ann {
namespace {
void CheckApprovedRevisions(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Review review({5, 7});
    review.record({{5, 7}, 1, 2, Role::annotator, 3, Verdict::submit, "ready", ""});
    review.record({{5, 7}, 1, 3, Role::reviewer, 3, Verdict::approve, "ok", ""});
    bench::measure(state, n, [&] {
        size_t hits = 0;
        for (unsigned i = 0; i < n; ++i) {
            hits += review.approved({5, 7 + i % 2});
        }
        return hits == n / 2;
    });
}

BENCHMARK(CheckApprovedRevisions)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::ann
