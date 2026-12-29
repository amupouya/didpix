#pragma once

/// @file
/// @brief Label integrity, class membership and explicit examination evidence.

#include <didpix/apps/doctor/report.hpp>
#include <didpix/ann/coverage.hpp>
#include <didpix/ann/schema.hpp>
#include <didpix/data/snapshot.hpp>

namespace didpix::apps::doctor {

/// Check annotation documents in an immutable snapshot. The host chooses
/// whether every sample requires a label file. Unknown scopes remain unknown.
void labels(Report &report, const data::Snapshot &snapshot, const ann::Schema &schema,
            bool require_files = true);

/// Resolve a particular region, class or time scope against measured overlaps.
/// A positive witness invalidates a negative only when it intersects that scope.
void coverage(Report &report, data::Ref sample, data::Id document, const ann::Coverage &scope,
              const ann::Schema &schema, std::span<const ann::Fact> facts, bool exhaustive);

} // namespace didpix::apps::doctor
