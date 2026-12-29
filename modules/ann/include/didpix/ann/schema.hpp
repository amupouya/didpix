#pragma once

/// @file
/// @brief Versioned class vocabularies, landmark topology and migration previews.

#include <didpix/ann/attr.hpp>
#include <array>
#include <compare>
#include <string_view>

namespace didpix::ann {

/// Class identity survives display-name changes across schema versions.
using ClassId = std::uint64_t;

/// Skeleton operations match landmark IDs independently of input positions.
using LandmarkId = std::uint64_t;

/// Pin class definitions before interpreting an annotation or migration.
using SchemaVersion = std::uint64_t;

struct Landmark {
    LandmarkId id;
    std::string name;

    /// Omit for a midline point. Every nontrivial pairing must be reciprocal.
    std::optional<LandmarkId> mirror = {};
    bool required = false;
    bool operator==(const Landmark &) const = default;
};

/// An undirected edge expressed in landmark IDs.
using Bone = std::array<LandmarkId, 2>;

/// Preserve source landmark order, independent of the IDs. Edges are
/// undirected. Flip indices reorder whole observations including visibility.
class Skeleton {
public:
    Skeleton() = default;

    /// Validate unique landmark identities, mirror pairs and bone endpoints.
    explicit Skeleton(std::vector<Landmark> points, std::vector<Bone> edges = {});

    [[nodiscard]] std::span<const Landmark> points() const & noexcept { return points_; }

    std::span<const Landmark> points() const && = delete;

    [[nodiscard]] std::span<const Bone> edges() const & noexcept { return edges_; }

    std::span<const Bone> edges() const && = delete;

    /// Resolve a landmark ID to its index in the declared point order.
    [[nodiscard]] std::optional<std::size_t> index(LandmarkId id) const noexcept;

    /// output[i] = input[flip()[i]]. No coordinate transform is implied.
    [[nodiscard]] std::span<const std::size_t> flip() const & noexcept { return flip_; }

    std::span<const std::size_t> flip() const && = delete;
    bool operator==(const Skeleton &) const = default;

private:
    std::vector<Landmark> points_;
    std::vector<Bone> edges_;
    std::vector<std::size_t> order_, flip_;
};

/// Parent means "is a". Required parts are separate composition links.
/// Each class has its own complete field set, without implicit inheritance.
struct Class {
    ClassId id;
    std::string name;
    std::vector<std::string> aliases = {};
    std::optional<ClassId> parent = {};
    std::optional<std::array<std::uint8_t, 3>> rgb = {};
    Attributes attributes{std::vector<Field>{}};
    Skeleton skeleton = {};
    std::vector<ClassId> required_parts = {};
};

struct Cardinality {
    std::size_t min = 1, max = 1;
    bool operator==(const Cardinality &) const = default;
};

/// The first class-assignment constraint that prevented acceptance.
enum class LabelError : std::uint8_t { none, count, unknown, duplicate };

/// Immutable, independently owned version. IDs and exact byte names,
/// including aliases, are unique within this version. All borrowed
/// definitions remain valid until the owning instance is replaced or destroyed.
class Schema {
public:
    /// Validate names, aliases, hierarchy and cardinality before publishing lookup indexes.
    Schema(SchemaVersion version, std::vector<Class> classes, Cardinality count = {},
           const std::stop_token &stop = {});

    [[nodiscard]] SchemaVersion version() const noexcept { return version_; }

    /// Allowed number of labels for one subject.
    [[nodiscard]] Cardinality count() const noexcept { return count_; }

    [[nodiscard]] std::span<const Class> classes() const & noexcept { return classes_; }

    std::span<const Class> classes() const && = delete;

    /// Find an exact class ID, returning null when it is absent.
    [[nodiscard]] const Class *find(ClassId id) const & noexcept;
    const Class *find(ClassId) const && = delete;

    /// Resolve a canonical name or alias using exact byte matching.
    [[nodiscard]] const Class *resolve(std::string_view name) const & noexcept;
    const Class *resolve(std::string_view) const && = delete;

    /// Includes self. Unknown endpoints throw out_of_range.
    [[nodiscard]] bool is_a(ClassId child, ClassId ancestor) const;

    /// Check label count, membership and uniqueness without modifying caller order.
    [[nodiscard]] LabelError check(std::span<const ClassId> labels) const;

private:
    struct Name {
        std::size_t owner, slot;
    };

    struct Interval {
        std::size_t begin, end;
    };

    [[nodiscard]] std::string_view text(Name key) const noexcept;
    [[nodiscard]] std::size_t position(ClassId id) const;
    SchemaVersion version_;
    Cardinality count_;
    std::vector<Class> classes_;
    std::vector<Name> names_;
    std::vector<Interval> intervals_;
};

/// Multiple targets for one source describe a split. An empty target
/// explicitly retires the source. Never infer a mapping from display names.
struct ClassMap {
    ClassId source;
    std::optional<ClassId> target;
    auto operator<=>(const ClassMap &) const = default;
};

/// Distinguish retirement from an unspecified mapping that could not be resolved.
enum class Mapping : std::uint8_t { mapped, split, retired, unresolved };

/// Changes for one candidate source-to-target mapping.
struct ClassChange {
    ClassMap link;
    Mapping mapping;
    bool merged = false, renamed = false, hierarchy = false, parts = false, skeleton = false;
};

/// A field restriction that existing annotations may violate after migration.
enum class FieldRisk : std::uint8_t { removed, required, type, count, values };

struct FieldConflict {
    ClassMap link;
    FieldId field;
    FieldRisk reason;
    bool operator==(const FieldConflict &) const = default;
};

/// A non-mutating comparison of two schemas, including potential field conflicts.
struct Migration {
    SchemaVersion from, to;
    Cardinality before, after;
    std::vector<ClassChange> changes;
    std::vector<ClassId> added;
    std::vector<FieldConflict> conflicts;
};

/// Preview only. Unspecified IDs match by identity or stay unresolved.
/// Report every candidate in source/target order. A split needs an explicit
/// per-instance decision. Field risks flag possible incompatibility without
/// reading objects. Added IDs are those absent from the source vocabulary.
/// Both limits are hard caps. Invalid mappings and equal versions are rejected.
[[nodiscard]] Migration preview(const Schema &from, const Schema &to,
                                std::span<const ClassMap> mappings, std::size_t max_changes,
                                std::size_t max_conflicts, const std::stop_token &stop = {});

} // namespace didpix::ann
