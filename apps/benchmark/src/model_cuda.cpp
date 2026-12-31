#include <didpix/apps/benchmark/model.hpp>
#include <didpix/model/cuda.hpp>
#include <stdexcept>

namespace didpix::apps::benchmark {
void resident(model::Session &s, Call c, std::span<const model::Resident> inputs,
              std::span<const model::Resident> outputs, model::Limits limits, size_t batched) {
    if (batched >= inputs.size()) {
        throw std::invalid_argument("Missing resident input");
    }
    const auto &shape = inputs[batched].value.layout().shape();
    if (c.rows.empty() || shape.empty() || shape.front() != c.rows.size()) {
        throw std::invalid_argument("Resident binding does not match batch");
    }
    if (limits.stop.stop_requested()) {
        throw std::runtime_error("Cancelled");
    }
    limits.stop = c.stop;
    const auto start = c.now();
    (void)model::run_device(s, inputs, outputs, limits,
                            c.phase == Phase::steady ? model::Phase::inference
                                                     : model::Phase::warmup);
    c.trace.record(
        {Stage::execute, start - c.start, c.now() - c.start, Clock::wall, Completion::combined});
}
} // namespace didpix::apps::benchmark
