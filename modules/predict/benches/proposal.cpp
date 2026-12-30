#include "check.hpp"
#include <didpix/predict/proposal.hpp>
#include <array>

namespace didpix::predict {
namespace {
void DeliverUniqueEvidence(benchmark::State &state) {
    const auto n = static_cast<size_t>(state.range(0));
    Classes classes(ann::Schema(4, {{1, "car"}}), {{1}}, Activation::probability);
    const ann::Context ctx{1, 2, 3, 4, 5, 6, 7, 8};
    const ann::Rejections rejected({});
    std::vector<Evidence> items;
    items.reserve(n);
    for (size_t i = 0; i < n; ++i) {
        items.push_back({i + 1, i + 1, 3, i, {1, .8, 0}, std::to_string(i)});
    }
    bench::measure(state, n, [&] {
        auto result = suggest(ctx, ctx, classes, items, rejected);
        return result.items.size() == n && result.repeated.empty() &&
               result.items.back().row == n - 1 &&
               result.items.front().proposal.state() == ann::Disposition::suggested;
    });
}

BENCHMARK(DeliverUniqueEvidence)->Arg(8192)->Arg(131072);
} // namespace
} // namespace didpix::predict
