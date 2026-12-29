#pragma once

/// @file
/// @brief Exact identities and reversible destination class numbering.

#include <didpix/ann/object.hpp>
#include <didpix/ann/schema.hpp>
#include <didpix/data/sample.hpp>
#include <string>
#include <variant>

namespace didpix::fmt {

enum class Entity {
    sample,
    asset,
    category,
    object,
    shape,
    track,
    sensor,
    sequence,
    segment,
    point,
    frame,
    relation,
    other
};

/// A wire identity only has meaning within its declared source scope.
struct Scope {
    std::string space;
    std::uint64_t dataset, document;
    Entity kind;
    std::optional<std::uint64_t> sensor = {}, sequence = {};
    auto operator<=>(const Scope &) const = default;
};

/// A source position identifies an anonymous record only for that revision.
struct Anonymous {
    std::uint64_t revision;
    std::string locator;
    auto operator<=>(const Anonymous &) const = default;
};

using WireId = std::variant<std::uint64_t, std::string, Anonymous>;

struct Identity {
    Scope scope;
    WireId external;
    std::uint64_t local;
    std::optional<data::Ref> sample = {};
    std::optional<ann::ObjectKey> object = {};

    /// Only textual keys have a byte-preserving dataset alias.
    [[nodiscard]] std::optional<data::Alias> alias() const & noexcept;
    std::optional<data::Alias> alias() const && = delete;
};

/// One-to-one bindings within each scope. Retain the input order for
/// diagnostics and prepare independent forward and reverse indices once.
class Ids {
public:
    explicit Ids(std::vector<Identity> rows, std::uint64_t max_local = UINT64_MAX,
                 data::Limits limits = {});

    [[nodiscard]] std::span<const Identity> rows() const & noexcept { return rows_; }

    std::span<const Identity> rows() const && = delete;

    /// Find an external ID within one scope. Missing identities return null.
    [[nodiscard]] const Identity *find(const Scope &scope, const WireId &key) const &;
    const Identity *find(const Scope &, const WireId &) const && = delete;

    /// Recover the original wire identity for a local ID in the specified scope.
    [[nodiscard]] const Identity *reverse(const Scope &scope, std::uint64_t local) const &;
    const Identity *reverse(const Scope &, std::uint64_t) const && = delete;

    /// Resolve in caller order. Repetitions and missing slots remain observable.
    [[nodiscard]] std::vector<std::optional<std::uint64_t>>
    resolve(const Scope &scope, std::span<const WireId> ids, data::Limits limits = {}) const;

private:
    std::vector<Identity> rows_;
    std::vector<std::size_t> forward_, reverse_;
};

/// Dense indices follow the supplied order, never the order of source rows.
/// The optional first index supports both zero- and one-based destinations.
class Classes {
public:
    explicit Classes(std::vector<ann::ClassId> order, std::uint64_t first = 0,
                     std::uint64_t last = UINT64_MAX, data::Limits limits = {});

    /// Look up a schema class in the ordered external vocabulary.
    [[nodiscard]] std::optional<std::uint64_t> encode(ann::ClassId id) const noexcept;

    /// Resolve a wire index without inventing a class for an unknown index.
    [[nodiscard]] std::optional<ann::ClassId> decode(std::uint64_t index) const noexcept;

    [[nodiscard]] std::span<const ann::ClassId> order() const & noexcept { return order_; }

    std::span<const ann::ClassId> order() const && = delete;

private:
    std::vector<ann::ClassId> order_;
    std::vector<std::size_t> index_;
    std::uint64_t first_;
};

struct Assignment {
    ann::ClassId source;

    /// Required for one-to-many splits. A choice must occur in the preview.
    std::optional<ann::ClassId> choice = {};
};

struct ClassBinding {
    ann::Mapping mapping;
    std::optional<ann::ClassId> target;
    std::optional<std::uint64_t> encoded;
    bool merged;
};

/// Retain the annotation provider's migration audit including field and
/// skeleton risks. A skipped destination class never gets a fallback index.
class ClassPlan {
public:
    ClassPlan(const ann::Schema &from, const ann::Schema &to, std::span<const ann::ClassMap> links,
              Classes destination, data::Limits limits = {});

    [[nodiscard]] const ann::Migration &audit() const & noexcept { return audit_; }

    const ann::Migration &audit() const && = delete;

    /// Resolve a batch of assignments against the prepared class mapping.
    [[nodiscard]] std::vector<ClassBinding> bind(std::span<const Assignment> rows,
                                                 data::Limits limits = {}) const;

private:
    Classes destination_;
    ann::Migration audit_;
};

} // namespace didpix::fmt
