#pragma once

/// @file
/// @brief Saved browser filters and bounded, revision-pinned pages.

#include <didpix/ann/coverage.hpp>
#include <didpix/data/select.hpp>
#include <didpix/data/snapshot.hpp>
#include <utility>

namespace didpix::apps::explorer {

/// All intervals are half-open. Dimensions refer to the requested media role.
/// Unknown evidence is counted separately and cannot establish a match.
struct Query {
    data::Id role = 0;
    std::optional<std::pair<data::Id, data::Id>> width, height, objects;
    std::optional<std::pair<double, double>> aspect;
    std::optional<data::Id> label;
    std::optional<ann::LabelFile> file;
    std::optional<ann::Examination> examination;
    bool include_quarantined = false;
    bool operator==(const Query &) const = default;
};

/// Persist the actual criteria so changing any field invalidates a continuation.
struct Cursor {
    Query query;
    data::Version snapshot;
    data::Key last;
};

/// The pinned snapshot owns all strings, slots and annotation references in each row.
struct Page {
    data::Snapshot snapshot;
    std::vector<data::Subject> items;
    std::optional<Cursor> next;
    std::size_t examined, unknown;
    bool complete;

    /// Access by visible position, never by the external sample ID.
    [[nodiscard]] const data::Sample &at(std::size_t index) const &;
    const data::Sample &at(std::size_t) const && = delete;
};

/// Stop at either the visible count or the scan budget. An empty page can have a successor.
/// No media is opened. Reuse the same query when following a cursor.
[[nodiscard]] Page page(const data::Snapshot &snapshot, const Query &query = {},
                        std::size_t count = 64, std::optional<Cursor> after = {},
                        data::Limits limits = {.rows = 4096, .bytes = 8u << 20, .output = 1024});

} // namespace didpix::apps::explorer
