#pragma once

/// @file
/// @brief Locate class migration effects across document and split boundaries.

#include <didpix/apps/annotator/gallery.hpp>
#include <didpix/ann/schema.hpp>

namespace didpix::apps::annotator {

struct Assignment {
    Focus focus;
    ann::SchemaVersion version;
    ann::ClassId label;
    std::optional<data::Id> split = {};
};

struct Impact {
    ann::Migration migration;
    /// Input order is retained, including unassigned samples.
    std::vector<Assignment> affected;
    /// A name change alone requires no rewrite of stored class IDs.
    std::vector<Assignment> remap;
};

/// Preview only. Explicit split decisions and field conflicts stay unresolved.
[[nodiscard]] Impact impact(const ann::Schema &from, const ann::Schema &to,
                            std::span<const ann::ClassMap> mapping,
                            std::span<const Assignment> rows, data::Limits limits = {});

} // namespace didpix::apps::annotator
