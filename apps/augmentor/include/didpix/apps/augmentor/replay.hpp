#pragma once

/// @file
/// @brief Materialize an execution from sealed choices without running the sampler.

#include <didpix/apps/augmentor/sample.hpp>

namespace didpix::apps::augmentor {

struct Step {
    data::Id id;
    std::variant<Warp, Effect> operation;
};

/// The pinned recipe provides fixed settings. The record supplies every
/// random value. Survival rules are separate and do not affect replay.
class Replay {
public:
    Replay(Sample sample, Source current);

    [[nodiscard]] const Sample &sample() const & noexcept { return sample_; }

    const Sample &sample() const && = delete;

    [[nodiscard]] std::span<const Step> steps() const & noexcept { return steps_; }

    std::span<const Step> steps() const && = delete;

    [[nodiscard]] Source output() const noexcept { return output_; }

private:
    Sample sample_;
    Source output_;
    std::vector<Step> steps_;
};

} // namespace didpix::apps::augmentor
