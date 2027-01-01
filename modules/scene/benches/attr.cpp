#include "check.hpp"
#include <didpix/scene/attr.hpp>

namespace didpix::scene {
namespace {
void ResolveStablePointIds(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Id> ids;
    for (unsigned i = 0; i < n; ++i) {
        ids.push_back(i + 17);
    }
    Attributes attrs({8, 9, 10}, n, {}, ids);
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            if (attrs.ref(i).index != i + 17) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ResolveStablePointIds)->Arg(4096)->Arg(65536);

void FilterPointAttributes(benchmark::State &state) {
    const auto n = static_cast<std::size_t>(state.range(0));
    constexpr Id base = Id{1} << 63;
    std::vector<Id> ids(n);
    std::vector<float> scores(n);
    std::vector<std::uint8_t> selected(n);
    for (std::size_t i = 0; i < n; ++i) {
        ids[i] = base + i % 5;
        scores[i] = static_cast<float>(i % 128);
    }
    const Attributes attrs(
        {}, n,
        {{"id", {std::as_bytes(std::span(ids)), tensor::DType::u64, tensor::Layout({n})}},
         {"score", {std::as_bytes(std::span(scores)), tensor::DType::f32, tensor::Layout({n})}}});
    const std::array conditions{Condition{"id", base + 1}, Condition{"score", Band{24, 63}}};
    bench::measure(state, n, [&] {
        attrs.where(conditions, selected);
        return selected[26] && !selected[25] && !selected[1];
    });
}

BENCHMARK(FilterPointAttributes)->Arg(1048579);
} // namespace
} // namespace didpix::scene
