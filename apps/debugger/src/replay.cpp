#include <didpix/apps/debugger/replay.hpp>

namespace didpix::apps::debugger {

Record::Record(Session session, pipe::Recording choices)
    : session_(std::move(session)), choices_(std::move(choices)) {
    session_.validate(choices_.key());
}

Execution replay(const Record &record, const Session &current, const pipe::Runner &runner,
                 std::span<const pipe::Feed> feeds, pipe::ReplayMode mode, pipe::TraceLimits trace,
                 std::stop_token stop) {
    auto expected = record.session().pins();
    if (mode == pipe::ReplayMode::policy) {
        expected.policy = current.pins().policy;
    } else if (mode != pipe::ReplayMode::exact) {
        throw std::invalid_argument("Replay cannot draw missing choices");
    }
    if (expected != current.pins() || !record.session().same_inputs(current)) {
        throw std::invalid_argument("Pinned input, model, schema or recipe changed");
    }
    auto &saved = record.choices();
    auto execute = [&](const pipe::RunKey &key) {
        auto result = runner.run(feeds, key, saved, mode, std::move(trace), stop);
        auto capture = Capture::adopt(current, std::move(result.trace), runner.plan());
        return Execution{Timeline(std::move(capture)), std::move(result.outputs),
                         std::move(result.stages)};
    };
    if (saved.key().policy == expected.policy) {
        return execute(saved.key());
    }
    auto key = saved.key();
    key.policy = expected.policy;
    return execute(key);
}

} // namespace didpix::apps::debugger
