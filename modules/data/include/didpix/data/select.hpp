#pragma once

/// @file
/// @brief Versioned selections, reusable value indexes and three-valued predicates.

#include <didpix/data/sample.hpp>
#include <didpix/data/snapshot.hpp>
#include <string>

namespace didpix::data {

/// Granularity of every member in an ordered selection.
enum class Level { sample, object, observation };

/// Preserve left order and append right-only members for a union.
enum class SetOp { unite, intersect, subtract };

/// Outcome of resolving one saved identity against newer evidence.
enum class Resolution { unchanged, changed, removed, unavailable, ambiguous };

/// Keep the original subject even when no unambiguous successor exists.
struct Resolved {
    Subject original;
    Resolution state;
    std::optional<Subject> current;
};

/// Ranked, unique exact references. Resolution only reports candidates.
class Selection {
public:
    /// Remove duplicate exact references while keeping their first positions.
    Selection(Version snapshot, Level level, std::span<const Subject> items, Limits limits = {});

    Version version() const { return version_; }

    Level level() const { return level_; }

    /// Borrow the stable queue order without copying its members.
    std::span<const Subject> items() const & { return items_; }

    std::span<const Subject> items() const && = delete;

    /// Combine selections at the same snapshot and granularity.
    Selection combine(const Selection &, SetOp, Limits = {}) const;

    /// Subtract selected samples from an explicit, complete snapshot.
    Selection complement(const Snapshot &, Limits = {}) const;

    /// Collapse focused subjects to their parent samples in first-seen order.
    Selection samples(Limits = {}) const;

    /// Sort by a pinned column. Missing values come last and ties use stable subject IDs.
    Selection ranked(const Column &, bool descending = false, Limits = {}) const;

    /// Resolve without changing the saved queue. Object versions are checked independently.
    std::vector<Resolved> resolve(const Snapshot &, Limits = {}) const;

private:
    Version version_;
    Level level_;
    std::vector<Subject> items_;
};

/// Immutable sorted postings for repeated equality and half-open range requests.
/// Returned subjects follow value order with stable key tie breaking. Only known cells match.
class Postings {
public:
    /// Build once and own the indexed values, including the bytes of text cells.
    Postings(const Column &, Level, Limits = {});

    /// Find exact matches of the declared scalar type.
    Selection equal(Value, Limits = {}) const;

    /// Select known values in the half-open interval [lower, upper).
    Selection range(Value lower, Value upper, Limits = {}) const;

    /// Count explicit missing cells in the indexed input.
    std::size_t missing() const;

    /// Report whether the producer declared the supplied column exhaustive.
    bool complete() const;

private:
    struct Index;
    std::shared_ptr<const Index> index_;
    Selection query(Value, std::optional<Value>, Limits) const;
};

/// Built-in sample properties and caller-supplied versioned columns.
enum class Field {
    id,
    locator,
    synthetic,
    quarantined,
    width,
    height,
    aspect,
    sensor,
    modality,
    time,
    count,
    label,
    layer,
    file,
    examination,
    projected
};

/// Boolean operators consume previous results and preserve unknown evidence.
enum class Op { equal, range, member, exists, both, either, negate };

/// Filter constants own their text so a saved expression outlives its input.
using Literal = std::variant<std::monostate, bool, Id, std::int64_t, double, std::string>;

/// Postfix predicate. Ranges include the lower bound and exclude the upper.
struct Term {
    Field field;
    Op op;
    std::vector<Literal> args;
    Id role = 0;
    Version column = {};
};

/// Object modes evaluate the entire predicate on each individual object before combining.
enum class Match { sample, any_object, all_objects };

/// Continue after the last examined key, including rows that failed the predicate.
struct Resume {
    Version snapshot, query;
    Key last;
};

/// An empty page can still have a continuation when the scan budget was exhausted.
struct Matches {
    std::vector<Subject> items;
    std::optional<Resume> next;
    std::size_t examined = 0, unknown = 0;
    bool complete = false;
};

/// Assign a new query revision when changing any parameter or projected input.
class Filter {
public:
    /// Validate operand arity and the final stack depth before scanning any records.
    Filter(Version query, Match match, std::vector<Term> expression);

    /// Return matching samples in key order and count inconclusive evaluations separately.
    Matches page(const Snapshot &, std::size_t count, std::span<const Column> inputs = {},
                 std::optional<Resume> after = {}, Limits = {}) const;

private:
    Version query_;
    Match match_;
    std::vector<Term> terms_;
};

} // namespace didpix::data
