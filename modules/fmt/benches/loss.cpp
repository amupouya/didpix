#include "check.hpp"
#include <didpix/fmt/loss.hpp>

namespace didpix::fmt {
namespace {
void AggregateFieldLoss(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Finding> losses;
    for (unsigned i = 0; i < n; ++i) {
        Subject subject{{{0, 7}, 4}, {2, 8}, ann::ObjectKey{i, 3}, Entity::object};
        losses.push_back({{subject, "mask"}, Change::approximated, "occupied bounds"});
    }
    bench::measure(state, n, [&] {
        Audit audit({"didpix.test", "1", "rows", "image", "detect"}, 8);
        audit.add(losses);
        auto r = std::move(audit).finish(true);
        return r.totals.objects == n && r.totals.fields == n;
    });
}

BENCHMARK(AggregateFieldLoss)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::fmt
