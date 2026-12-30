#include "check.hpp"
#include <didpix/ann/edit.hpp>

namespace didpix::ann {
namespace {
void PreviewRelabelBatch(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    auto schema = std::make_shared<const Schema>(1, std::vector<Class>{{1, "cat"}, {2, "dog"}});
    EditLimits limits{{1, 16, 16, 128, 8}, n, n, 1u << 28};
    std::vector<Record> rows;
    Batch batch{7, "correct"};
    for (unsigned i = 0; i < n; ++i) {
        rows.push_back(Record{Object{{i, 0}, 42, 1, {{1}}}});
        batch.changes.push_back({i, 0, Record{Object{{i, 1}, 42, 1, {{2}}}}});
    }
    Document doc(schema, 7, limits, std::move(rows));
    bench::measure(state, n, [&] {
        auto edit = doc.preview(batch);
        return edit.changes().size() == n &&
               edit.changes().back().after->object.labels.front().id == 2;
    });
}

BENCHMARK(PreviewRelabelBatch)->Arg(256)->Arg(4096);

void PreviewFirstAnswers(benchmark::State &state) {
    const auto n = static_cast<size_t>(state.range(0));
    auto schema = std::make_shared<const Schema>(1, std::vector<Class>{{1, "cat"}});
    Document doc(schema, 7, {{1, 16, 16, 128, 8}, n, n, 1u << 28});
    Batch batch{7, "review"};
    Context c{42, 3, 5, 1, 6, 7, 8, 9};
    for (size_t i = 0; i < n; ++i) {
        auto p = std::make_shared<const Proposal>(Candidate{i, i, c, .75, "item"});
        batch.answers.push_back({i, c, {Disposition::rejected, 2, 3, "incorrect"}, {}, p});
    }
    bench::measure(state, n, [&] {
        auto edit = doc.preview(batch);
        return edit.answers().size() == n && !edit.answers().front().before &&
               edit.answers().back().after->state() == Disposition::rejected;
    });
}

BENCHMARK(PreviewFirstAnswers)->Arg(1)->Arg(100)->Arg(10000);
} // namespace
} // namespace didpix::ann
