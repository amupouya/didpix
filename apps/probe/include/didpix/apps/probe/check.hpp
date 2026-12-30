#pragma once

/// @file
/// @brief Evaluate offline calibration evidence against a pinned profile.

#include <didpix/apps/probe/profile.hpp>
#include <didpix/apps/probe/diff.hpp>

namespace didpix::apps::probe {

enum class Verdict { pass, changed, wrong_source, wrong_revision, missing };

struct Check {
    Verdict verdict;
    std::optional<Delta> delta;
};

/// Require the original calibration input and profile revision. A different
/// shape, dtype or value outside the reference tolerance fails the check.
[[nodiscard]] Check check(const Profile &profile, uint64_t revision, tensor::View source,
                          std::optional<Capture> actual, std::stop_token stop = {});

} // namespace didpix::apps::probe
