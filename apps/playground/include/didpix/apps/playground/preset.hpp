#pragma once

/// @file
/// @brief Save and restore bounded versioned recipes, including disabled operations.

#include <didpix/apps/playground/recipe.hpp>
#include <string>

namespace didpix::apps::playground {

/// Locale-independent DPPLAY text. Presets contain parameters and identities,
/// never source pixels, file paths or executable code.
[[nodiscard]] std::string save(const Recipe &recipe, size_t max_bytes = 16u << 20);
/// Check the wire version, enum domains, identities, lengths and numeric
/// syntax. Plan validates settings against an actual input image.
[[nodiscard]] Recipe load(std::string_view text, size_t max_steps = 4096,
                          size_t max_bytes = 16u << 20);

} // namespace didpix::apps::playground
