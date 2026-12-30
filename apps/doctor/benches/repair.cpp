#include "check.hpp"
#include <didpix/apps/doctor/repair.hpp>
#include <didpix/apps/doctor/labels.hpp>

namespace didpix::apps::doctor {
namespace {
void PreviewClipping(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    data::Ref sample{{1, 4}, 3};
    Box rows[]{{{2, {9, 1}}, 4, 7, {-2, 1, 6, 5}}};
    geo::XYXY window{0, 0, 10, 10};
    Report report({1, 3});
    boxes(report, sample, rows, window);
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            benchmark::ClobberMemory();
            auto plan = preview(report, 0, sample, rows[0], window);
            if (!plan || plan->after != geo::XYXY{0, 1, 6, 5}) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(PreviewClipping)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::doctor
