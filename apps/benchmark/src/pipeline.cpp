#include <didpix/apps/benchmark/pipeline.hpp>
#include <stdexcept>

namespace didpix::apps::benchmark {
predict::Execution pipeline(const predict::Worker &w, Call c, const Decode &decode,
                            predict::Budget b, const Render &render) {
    if (!decode || c.rows.empty() || c.rows.size() > b.items) {
        throw std::invalid_argument("Invalid decode request");
    }
    std::vector<predict::Request> inputs;
    inputs.reserve(c.rows.size());
    const auto start = c.now();
    for (auto &row : c.rows) {
        if (c.stop.stop_requested()) {
            throw std::runtime_error("Cancelled");
        }
        inputs.push_back(decode(row));
    }
    c.trace.record({Stage::media_decode, start - c.start, c.now() - c.start});
    return pipeline(w, c, inputs, b, render);
}

predict::Execution pipeline(const predict::Worker &w, Call c,
                            std::span<const predict::Request> batch, predict::Budget b,
                            const Render &render) {
    if (batch.size() != c.rows.size()) {
        throw std::invalid_argument("Missing prediction inputs");
    }
    for (size_t i = 0; i < batch.size(); ++i) {
        if (batch[i].id != c.rows[i].id) {
            throw std::invalid_argument("Reordered inputs");
        }
    }
    auto at = c.now() - c.start;
    auto result = predict::run(w, batch, b, c.stop);
    // Predict reports three consecutive intervals in its own steady clock.
    auto stage = [&](Stage id, std::chrono::nanoseconds ns,
                     Completion completion = Completion::ready) {
        auto end = at + static_cast<Tick>(ns.count());
        c.trace.record({id, at, end, Clock::wall, completion});
        at = end;
    };
    stage(Stage::prepare, result.prepare);
    stage(Stage::execute, result.execute, Completion::combined);
    stage(Stage::decode, result.decode);
    if (render) {
        const auto start = c.now();
        render(result.images);
        c.trace.record({Stage::render, start - c.start, c.now() - c.start});
    }
    return result;
}
} // namespace didpix::apps::benchmark
