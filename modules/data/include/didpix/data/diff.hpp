#pragma once

#include <didpix/data/sample.hpp>
#include <didpix/data/snapshot.hpp>
#include <bitset>

namespace didpix::data {

enum class Aspect {
    membership,
    locator,
    alias,
    asset,
    encoded,
    pixels,
    dimensions,
    metadata,
    source,
    timing,
    calibration,
    annotation,
    schema,
    classes,
    geometry,
    review,
    coverage,
    groups,
    partition,
    quarantine,
    lineage,
    count
};

using Aspects = std::bitset<static_cast<std::size_t>(Aspect::count)>;

enum class Kind { added, removed, modified, equivalent, unresolved };

struct Difference {
    std::optional<Ref> before, after;
    Kind kind;
    Aspects changed, unknown;
    bool differs(Aspect a) const { return changed.test(static_cast<std::size_t>(a)); }
    bool uncertain(Aspect a) const { return unknown.test(static_cast<std::size_t>(a)); }
};

/// Compare by role and document ID. Caller supplies complete opposite-side evidence for absence.
Difference compare(const Sample *before, const Sample *after, bool absence_known = true,
                   Limits = {});

struct DiffCursor {
    Version before, after;
    std::size_t left_block, left_row, right_block, right_row;
    bool include_equal;
};

struct Differences {
    std::vector<Difference> rows;
    Aspects manifest;
    std::optional<DiffCursor> next;
    std::size_t examined = 0, shared = 0;
    bool complete = false;
};

Aspects compare(const Manifest &, const Manifest &);

/// Merge ordered blocks. Unmatched records in incomplete inputs remain unresolved.
Differences diff(const Snapshot &, const Snapshot &, std::size_t count, bool include_equal = false,
                 std::optional<DiffCursor> after = {}, Limits = {});

struct Correspondence {
    Key before, after;
};

/// Only supplied cross-dataset pairs are in scope. Non-bijective pairs are unresolved.
std::vector<Difference> align(const Snapshot &, const Snapshot &, std::span<const Correspondence>,
                              Limits = {});

} // namespace didpix::data
