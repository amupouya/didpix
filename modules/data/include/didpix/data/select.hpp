#pragma once

#include <didpix/data/sample.hpp>
#include <didpix/data/snapshot.hpp>
#include <string>

namespace didpix::data {

enum class Level { sample, object, observation };

enum class SetOp { unite, intersect, subtract };

enum class Resolution { unchanged, changed, removed, unavailable, ambiguous };

struct Resolved {
    Subject original;
    Resolution state;
    std::optional<Subject> current;
};

/// Ranked, unique exact references. Resolution only reports candidates.
class Selection {
public:
    Selection(Version snapshot, Level level, std::span<const Subject> items, Limits limits = {});
    Version version() const { return version_; }
    Level level() const { return level_; }
    std::span<const Subject> items() const & { return items_; }
    std::span<const Subject> items() const && = delete;
    Selection combine(const Selection &, SetOp, Limits = {}) const;
    Selection complement(const Snapshot &, Limits = {}) const;
    Selection samples(Limits = {}) const;
    Selection ranked(const Column &, bool descending = false, Limits = {}) const;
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
    Postings(const Column &, Level, Limits = {});
    Selection equal(Value, Limits = {}) const;
    Selection range(Value lower, Value upper, Limits = {}) const;
    std::size_t missing() const;
    bool complete() const;

private:
    struct Index;
    std::shared_ptr<const Index> index_;
    Selection query(Value, std::optional<Value>, Limits) const;
};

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

enum class Op { equal, range, member, exists, both, either, negate };

using Literal = std::variant<std::monostate, bool, Id, std::int64_t, double, std::string>;

/// Postfix predicate. Ranges include the lower bound and exclude the upper.
struct Term {
    Field field;
    Op op;
    std::vector<Literal> args;
    Id role = 0;
    Version column = {};
};

enum class Match { sample, any_object, all_objects };

struct Resume {
    Version snapshot, query;
    Key last;
};

struct Matches {
    std::vector<Subject> items;
    std::optional<Resume> next;
    std::size_t examined = 0, unknown = 0;
    bool complete = false;
};

/// Assign a new query revision when changing any parameter or projected input.
class Filter {
public:
    Filter(Version query, Match match, std::vector<Term> expression);
    Matches page(const Snapshot &, std::size_t count, std::span<const Column> inputs = {},
                 std::optional<Resume> after = {}, Limits = {}) const;

private:
    Version query_;
    Match match_;
    std::vector<Term> terms_;
};

} // namespace didpix::data
