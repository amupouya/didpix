#pragma once

/// @file
/// @brief Audit explicitly supplied external weights without discovering paths.

#include <didpix/apps/inspector/artifact.hpp>

namespace didpix::apps::inspector {

enum class FileState { missing, short_file, invalid, present, verified };

struct Resource {
    /// Indices into Description::manifest keep ranges and tensor names in one place.
    std::vector<size_t> entries;
    uint64_t required = 0;
    std::optional<size_t> supplied;
    std::string digest;
    FileState state = FileState::missing;
};

struct Inventory {
    std::map<std::string, Resource> resources;
    [[nodiscard]] bool complete() const;
};

/// Group shared resources by location. Present means ranges fit, verified
/// additionally means that the declared file checksum was checked.
[[nodiscard]] Inventory files(const Artifact &artifact, const model::Files &supplied = {},
                              std::stop_token stop = {});

} // namespace didpix::apps::inspector
