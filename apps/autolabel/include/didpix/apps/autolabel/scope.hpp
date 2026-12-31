#pragma once

/// @file
/// @brief Resolve a versioned work list without fetching media or executing a model.
#include <didpix/data/select.hpp>

namespace didpix::apps::autolabel {
enum class Exclusion {
    none,
    unavailable,
    stale,
    denied,
    locked,
    protected_split,
    negative,
    reviewed,
    ignored
};

/// Permissions come from the host. Missing labels cannot establish a negative.
struct Access {
    bool permitted = false, locked = false, holdout = false, reviewed = false;
    bool allow_reviewed = false;
};

struct Source {
    data::Version snapshot;
    data::Subject subject;
    data::Version asset;
    data::Id document, role;
    std::optional<data::Id> frame = {}, timebase = {}, segment = {};
    std::optional<scene::Time> tick = {};
    std::optional<scene::Source> sensor = {};
    std::optional<data::Version> calibration = {};
    std::optional<data::Id> coordinates = {};
    std::optional<data::Window> interval = {};
    std::optional<data::Id> region = {};
    std::optional<data::Id> stream = {};
    std::optional<scene::Time> time = {};
    std::optional<data::Version> sync = {}, elements = {}, units = {};
    bool operator==(const Source &) const = default;
};

struct Member {
    Source source;
    Exclusion reason;
    std::optional<ann::LabelFile> file = {};
    std::optional<ann::Examination> examination = {};
};

/// Access entries follow ranked selection order. A focused role overrides the default.
[[nodiscard]] std::vector<Member> plan(const data::Snapshot &snapshot,
                                       const data::Selection &selection, data::Id role,
                                       data::Id document, std::span<const Access> access,
                                       data::Limits limits = {});
} // namespace didpix::apps::autolabel
