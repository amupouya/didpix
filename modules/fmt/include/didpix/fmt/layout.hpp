#pragma once

/// @file
/// @brief Resolve logical resources from an explicit inventory without filesystem access.

#include <didpix/io/range.hpp>
#include <didpix/io/reader.hpp>
#include <compare>
#include <optional>
#include <span>
#include <stop_token>
#include <string>
#include <string_view>
#include <vector>

namespace didpix::fmt {

struct ResourceKey {
    std::uint64_t id, version;
    auto operator<=>(const ResourceKey &) const = default;
};
enum class PathCase { exact, ascii_fold };
enum class State { present, empty, missing, unreadable, malformed, unsupported, unlabelled };

struct Entry {
    ResourceKey key;
    std::string path;
    std::uint64_t size;
    State state = State::present;
    std::string role = {};
};

/// Ranges are relative to the start of the supplied resource at the
/// reader's current cursor. Resolution checks both version and extent.
struct Embedded {
    ResourceKey parent;
    io::Range range;

    /// Check the parent resource identity before opening the embedded byte window.
    [[nodiscard]] io::Reader open(const Entry &resource, io::Reader reader) const;
};

struct LayoutLimits {
    std::size_t entries = 1u << 24, bytes = 512u << 20, matches = 1u << 24;
    std::stop_token stop = {};
};

/// Map separators to slash and optionally fold ASCII letters for matching.
/// Absolute names, schemes, empty components, NUL and dot segments are invalid.
[[nodiscard]] std::string relative_path(std::string_view path, PathCase policy = PathCase::exact);

struct Membership {
    std::size_t entry;
    std::string_view split;
};
enum class Conflict { duplicate, alias, duplicate_key, overlap, repeated_member, prefix };

struct Collision {
    Conflict kind;
    std::size_t first, second;
};

/// One permitted pairing by root-relative stem and suffix. Roots may be empty.
/// A label is never shared between multiple media with an ambiguous stem.
struct PairRule {
    std::string_view media_root, label_root;
    std::span<const std::string_view> media_suffixes;
    std::string_view label_suffix;
};

struct Association {
    std::optional<std::size_t> media, label;
    enum class Kind { paired, missing, orphan, ambiguous } kind;
};

/// Indices in all results refer to the original inventory order.
/// Each prepared layout owns its strings and preserves their original spelling.
class Layout {
public:
    explicit Layout(std::vector<Entry> entries, PathCase policy = PathCase::exact,
                    const LayoutLimits &limits = {});

    [[nodiscard]] std::span<const Entry> entries() const & noexcept { return entries_; }

    std::span<const Entry> entries() const && = delete;

    /// Return every path match, including case collisions, in input order.
    [[nodiscard]] std::span<const std::size_t> find(std::string_view path) const &;
    std::span<const std::size_t> find(std::string_view) const && = delete;

    /// One witness per additional conflicting entry, including file/directory conflicts.
    [[nodiscard]] std::vector<Collision> conflicts(const LayoutLimits &limits = {}) const;

    /// Endpoints for split conflicts index the input memberships.
    [[nodiscard]] std::vector<Collision> splits(std::span<const Membership> members,
                                                const LayoutLimits &limits = {}) const;

    /// Pair each relative stem once. Ambiguity produces one record per endpoint.
    [[nodiscard]] std::vector<Association> pair(const PairRule &rule,
                                                const LayoutLimits &limits = {}) const;

private:
    PathCase policy_;
    std::vector<Entry> entries_;
    std::vector<std::string> paths_;
    std::vector<std::size_t> order_, keys_;
};

} // namespace didpix::fmt
