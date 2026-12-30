#include "check.hpp"
#include <didpix/apps/cleaner/keep.hpp>

namespace didpix::apps::cleaner {
namespace {
void SelectReviewedDuplicate(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    data::Ref a{{1, 1}, 2}, b{{1, 2}, 1};
    Comparison equal{{a, b, 0}, Match::exact, std::numeric_limits<double>::infinity()};
    data::Focus object{3, {4, 5}};
    Copy copies[]{{a, 90, {}, true}, {b, 20, {&object, 1}, true}};
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            auto plan = keep(copies, {&equal, 1});
            if (plan.representative != b || plan.sharpest != a) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(SelectReviewedDuplicate)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::cleaner
