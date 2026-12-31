#include "check.hpp"
#include "../tests/fixture.hpp"
#include <didpix/apps/autolabel/decide.hpp>

namespace didpix::apps::autolabel {
namespace {
void PreviewDecisions(benchmark::State &state) {
    auto t = test::ticket();
    const auto n = size_t(state.range(0));
    Inbox box;
    box.open(t);
    Delivery delivery{t, {}};
    std::vector<Choice> choices;
    for (size_t i = 0; i < n; ++i) {
        delivery.items.push_back(test::item(t, i, i));
        choices.push_back({{1, 4, i}, {ann::Disposition::accepted, 2, 7, "reviewed"}});
    }
    auto live = test::live(t);
    if (box.receive(std::move(delivery), live, ann::Rejections({})).admitted.size() != n) {
        throw std::logic_error("Admission failed");
    }
    ann::Document doc(test::schema(), 1, {{1, 16, 16, 128, 8}, n, n, 1u << 28});
    bench::measure(state, n, [&] {
        auto draft = preview(box, {1, 4, doc}, 1, choices, live);
        return draft.edit() && draft.edit()->answers().size() == n &&
               draft.edit()->changes().size() == n;
    });
}

BENCHMARK(PreviewDecisions)->Arg(1)->Arg(100)->Arg(10000);
} // namespace
} // namespace didpix::apps::autolabel
