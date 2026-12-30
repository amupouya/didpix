#include "check.hpp"
#include <didpix/apps/review/match.hpp>

namespace didpix::apps::review {
namespace {
void MatchReviewedBoxes(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Box> a, b;
    for (unsigned i = 0; i < n; ++i) {
        geo::XYXY rect{2. * i, 0, 2. * i + 1, 1};
        a.push_back({{i + 1, 1}, i % 32, rect});
        b.push_back({{i + 1, 2}, i % 32, rect});
    }
    bench::measure(state, n, [&] {
        auto out = match({}, {1, 1}, a, {2, 1}, b);
        return out.rows.size() == n && out.pairs == size_t(n) * n / 32 &&
               !out.rows.back().disputed();
    });
}

BENCHMARK(MatchReviewedBoxes)->Arg(1024)->Arg(8192);
} // namespace
} // namespace didpix::apps::review
