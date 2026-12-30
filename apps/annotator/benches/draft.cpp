#include "check.hpp"
#include <didpix/apps/annotator/draft.hpp>

namespace didpix::apps::annotator {
namespace {
void UndoRedoDraft(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    auto schema =
        std::make_shared<const ann::Schema>(1, std::vector<ann::Class>{{1, "dog"}, {2, "cat"}});
    std::vector<ann::Record> rows;
    std::vector<Target> targets;
    for (unsigned i = 1; i <= n; ++i) {
        rows.push_back({{{i, 1}, 10 + i, 1, {{1}}}});
        targets.push_back({10 + i, {i, 1}});
    }
    ann::Document doc(schema, 7, {{1, 8, 8, 128, 1}, n, n, 1u << 28}, std::move(rows));
    ann::Label cat{2};
    Draft draft({22, 7}, 1, std::move(doc), 1u << 28);
    auto &d = draft.history().document();
    draft.apply(preview(d, {relabel(d, 7, targets, {&cat, 1}, n)}));
    bench::measure(state, 2 * n, [&] {
        auto head = draft.history().document().head();
        draft.undo(head);
        draft.redo(head + 1);
        return draft.history().document().head() == head + 2;
    });
}

BENCHMARK(UndoRedoDraft)->Arg(256)->Arg(4096);
} // namespace
} // namespace didpix::apps::annotator
