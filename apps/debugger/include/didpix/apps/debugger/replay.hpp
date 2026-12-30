#pragma once

/// @file
/// @brief Replay a sealed run with exact source revisions and no new sampling.

#include <didpix/apps/debugger/timeline.hpp>
#include <didpix/pipe/run.hpp>

namespace didpix::apps::debugger {

class Record {
public:
    Record(Session session, pipe::Recording choices);

    [[nodiscard]] const Session &session() const & noexcept { return session_; }

    const Session &session() const && = delete;

    [[nodiscard]] const pipe::Recording &choices() const & noexcept { return choices_; }

    const pipe::Recording &choices() const && = delete;

private:
    Session session_;
    pipe::Recording choices_;
};

struct Execution {
    Timeline timeline;
    std::vector<pipe::Product> outputs;
    std::vector<pipe::Report> stages;
};

/// Policy mode permits only a new policy revision. The host binds the
/// corresponding adapters, while the original random choices stay fixed.
[[nodiscard]] Execution replay(const Record &record, const Session &current,
                               const pipe::Runner &runner, std::span<const pipe::Feed> feeds,
                               pipe::ReplayMode mode = pipe::ReplayMode::exact,
                               pipe::TraceLimits trace = {}, std::stop_token stop = {});

} // namespace didpix::apps::debugger
