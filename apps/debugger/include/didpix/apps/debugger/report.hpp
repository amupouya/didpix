#pragma once

/// @file
/// @brief Decide offline regression checks and produce payload-free diagnostic summaries.

#include <didpix/apps/debugger/branch.hpp>
#include <didpix/apps/debugger/object.hpp>

namespace didpix::apps::debugger {

enum class Verdict { pass, fail, inconclusive, incompatible };
enum class Advice { none, inspect, recapture, pixel_probe };

struct Audit {
    Verdict verdict;
    Advice advice;
    Comparison comparison;
};

/// A pass requires complete, comparable evidence and matching versions.
/// Differences visible after a gap still fail the test, with uncertain cause.
[[nodiscard]] Audit check(const Timeline &actual, const Timeline &baseline,
                          tensor::Tolerance tolerance = {}, data::Limits limits = {});

struct DiagnosisReport {
    Advice advice;
    bool incomplete;
    std::vector<Port> observed;
    std::vector<Port> established;
};

/// Separate first recorded facts from proven attribution. With only a final
/// observation, recommend probing effective behavior when provenance is absent.
[[nodiscard]] DiagnosisReport explain(const History &history, bool final_only = false);
/// Produce bounded JSON without payloads, free-text reasons or object IDs.
/// Redaction (default) also omits port identities.
[[nodiscard]] std::string summary(const Audit &audit, bool redact = true,
                                  size_t max_bytes = 1u << 20);

} // namespace didpix::apps::debugger
