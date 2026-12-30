#pragma once

/// @file
/// @brief Separate measured input properties from estimates, alternatives and next experiments.

#include <didpix/apps/probe/infer.hpp>
#include <didpix/apps/probe/check.hpp>
#include <string>

namespace didpix::apps::probe {

enum class Evidence { unknown, ambiguous, estimated };

struct Report {
    /// Measured across the entire capture, independent of the selected sample.
    Facts measured;
    size_t item;
    Evidence evidence;
    Inference estimates;
};

[[nodiscard]] Report analyze(img::View source, Capture actual, size_t item = 0,
                             const Search &options = {});
/// Payload-free JSON for logs. Keep the typed report for all ranked alternatives.
[[nodiscard]] std::string summary(const Report &report, size_t max_bytes = 16384);
[[nodiscard]] std::string summary(const Check &check);

} // namespace didpix::apps::probe
