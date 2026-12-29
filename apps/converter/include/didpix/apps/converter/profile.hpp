#pragma once

/// @file
/// @brief Separate wire-format evidence from implemented conversion routes.

#include <didpix/fmt/profile.hpp>

namespace didpix::apps::converter {

/// Add schema-specific profiles such as tf::profile(schema) and custom::profile(mapping).
/// Duplicate keys are ambiguous and rejected by the catalog.
[[nodiscard]] fmt::Profiles profiles(std::vector<fmt::Profile> configured = {});

enum class Route { unavailable, adapters_only, coco_to_yolo };

/// Require source reading, target writing and independent target reading.
/// Partial support still requires per-record preflight before staging.
[[nodiscard]] Route route(const fmt::Profiles &catalog, const fmt::ProfileKey &source,
                          const fmt::ProfileKey &target);
} // namespace didpix::apps::converter
