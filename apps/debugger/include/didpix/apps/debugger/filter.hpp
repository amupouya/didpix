#pragma once

/// @file
/// @brief Check a recorded filtering decision against measured evidence and a pinned policy.

#include <didpix/apps/debugger/object.hpp>
#include <didpix/ann/policy.hpp>

namespace didpix::apps::debugger {

enum class Finding { expected, suspect, unknown };

struct Diagnosis {
    Finding finding;
    std::optional<ann::Decision> expected;
};

/// Use only evidence for the same object and stage. A missing measurement,
/// stale policy or uncertain path cannot substantiate a defect.
[[nodiscard]] Diagnosis diagnose(const Observation &observed, const ann::Measurement &measurement,
                                 ann::SchemaVersion schema, const ann::Policy &policy);
/// Reevaluate already measured visibility and size with another rule version.
/// Neither the source geometry nor the recorded decisions are mutated.
[[nodiscard]] std::vector<pipe::Verdict> reconsider(std::span<const pipe::Derived> labels,
                                                    ann::SchemaVersion schema,
                                                    const ann::Policy &policy,
                                                    pipe::LabelLimits limits = {});

} // namespace didpix::apps::debugger
