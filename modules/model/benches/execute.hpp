#pragma once

#include "check.hpp"
#include "affine.hpp"
#include <didpix/model/run.hpp>

namespace didpix::model::fixture {
static void dispatch(benchmark::State &state, bool gpu) {
    const auto n = static_cast<unsigned>(state.range(0));
    const auto source = affine();
    Session session(backend(gpu), Graph(source), source, roles);
    const Rows data(n);
    const Input inputs[]{{"x", data.x()}, {"bias", data.bias()}};
    const Output outputs[]{{"y"}};
    bench::measure(state, n, [&] {
        const auto result = run(session, inputs, outputs);
        return result.outputs.size() == 1 && check(result.outputs[0].read().flat(), 0, n);
    });
}
} // namespace didpix::model::fixture
