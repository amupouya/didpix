#pragma once

/// @file
/// @brief Reevaluate recorded measurements independently of random choices and image execution.

#include <didpix/apps/augmentor/labels.hpp>

namespace didpix::apps::augmentor {

/// A geometric loss has no surviving shape even when the policy asks for review.
/// The decision retains the original policy recommendation in that case.
struct Outcome {
    pipe::Witness witness;
    Footprint original;
    ann::Decision decision;
    std::optional<data::Id> stage;
    bool lost;
    std::optional<double> visibility, size;

    [[nodiscard]] bool dropped() const noexcept {
        return lost || decision.action == ann::Action::drop;
    }
};

struct Assessment {
    Source source;
    data::Version recipe;
    Seed seed;
    ann::SchemaVersion schema;
    data::Id policy;
    std::vector<Outcome> rows;
    /// Geometric operations in execution order, independent of policy.
    std::vector<data::Id> stages = {};
};

/// The first terminal loss wins. A review or ignore is retained until a
/// stricter outcome occurs. Measure unchanged inputs at full visibility.
[[nodiscard]] Assessment assess(const Evidence &evidence, ann::SchemaVersion schema,
                                const ann::Policy &policy, data::Limits limits = {});

} // namespace didpix::apps::augmentor
