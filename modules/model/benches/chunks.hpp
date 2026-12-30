#pragma once

#include "check.hpp"
#include "affine.hpp"
#include <didpix/model/batch.hpp>
#include <numeric>

namespace didpix::model::fixture {
static void chunks(benchmark::State &state, bool gpu) {
    const auto n = static_cast<unsigned>(state.range(0));
    const auto capacity = static_cast<unsigned>(state.range(1));
    const auto source = affine();
    Session session(backend(gpu), Graph(source), source, roles);
    const Rows data(n);
    const Input inputs[]{{"bias", data.bias()}, {"x", data.x()}};
    std::vector<std::uint64_t> ids(n);
    std::iota(ids.begin(), ids.end(), 0);
    const Batch spec{{"x"}, capacity, {"y"}};
    bench::measure(state, n, [&] {
        size_t seen = 0;
        bool valid = true;
        const auto result = batch(session, inputs, ids, spec, [&](auto keys, Result &&row) {
            valid &= !keys.empty() && keys.front() == seen &&
                     keys.back() == seen + keys.size() - 1 && row.outputs.size() == 1 &&
                     check(row.outputs[0].read().flat(), seen, keys.size());
            seen += keys.size();
        });
        return valid && seen == n && result.delivered == n &&
               result.calls == (n + capacity - 1) / capacity;
    });
}
} // namespace didpix::model::fixture
