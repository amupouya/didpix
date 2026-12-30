#include "check.hpp"
#include <didpix/ann/object.hpp>

namespace didpix::ann {
namespace {
void ValidateClassifications(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Schema schema(5, {{7, "bike"}, {3, "vehicle"}}, {1, 2});
    std::vector<Object> rows;
    for (unsigned i = 0; i < n; ++i) {
        rows.push_back(
            {{i, 8}, 42, 5, {{7, {}, true, .5}, {3}}, Subject::sample, Origin::imported});
    }
    bench::measure(state, n, [&] {
        for (auto &row : rows) {
            validate(row, schema, {1, 0, 0, 0, 0});
        }
        return rows.back().key.id == n - 1;
    });
}

BENCHMARK(ValidateClassifications)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::ann
