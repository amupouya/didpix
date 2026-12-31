#include <didpix/apps/benchmark/model.hpp>
#include <stdexcept>

namespace didpix::apps::benchmark {
Spec identify(Spec s, const model::Session &session) {
    const auto &id = session.identity();
    s.model = id.digest;
    s.runtime = id.engine + "@" + id.version;
    s.device = id.device;
    s.sidecars = id.files;
    s.threads = id.options.threads;
    if (!id.options.optimize) {
        s.runtime += "/unoptimized";
    }
    if (id.cuda) {
        s.runtime += "/arena=" + std::to_string(id.cuda->arena_bytes) +
                     "/io=" + std::to_string(id.cuda->io_bytes);
    }
    validate(s);
    return s;
}

namespace {
void rows(Call c, const tensor::Shape &shape) {
    if (c.rows.empty() || shape.empty() || shape.front() != c.rows.size()) {
        throw std::invalid_argument("Binding does not match batch");
    }
}

model::Phase phase(Call c) {
    return c.phase == Phase::steady ? model::Phase::inference : model::Phase::warmup;
}

void record(Call c, Tick begin) {
    c.trace.record(
        {Stage::execute, begin - c.start, c.now() - c.start, Clock::wall, Completion::combined});
}
} // namespace

model::Result dispatch(model::Session &s, Call c, Feed feed, model::Limits limits) {
    if (feed.batched) {
        if (*feed.batched >= feed.inputs.size()) {
            throw std::invalid_argument("Missing batch input");
        }
        rows(c, feed.inputs[*feed.batched].value.layout().shape());
    } else if (c.rows.size() != 1) {
        throw std::invalid_argument("Unbatched model requires one item");
    }
    if (limits.stop.stop_requested()) {
        throw std::runtime_error("Cancelled");
    }
    limits.stop = c.stop;
    const auto start = c.now();
    auto result = model::run(s, feed.inputs, feed.outputs, limits, phase(c));
    record(c, start);
    return result;
}
#ifndef DIDPIX_BENCHMARK_CUDA
void resident(model::Session &, Call, std::span<const model::Resident>,
              std::span<const model::Resident>, model::Limits, size_t) {
    throw std::logic_error("Resident dispatch requires the CUDA backend");
}
#endif
} // namespace didpix::apps::benchmark
