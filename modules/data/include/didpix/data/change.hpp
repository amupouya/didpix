#pragma once

/// @file
/// @brief Checked dataset previews, in-memory publication and compensating revisions.

#include <didpix/data/sample.hpp>
#include <didpix/data/snapshot.hpp>
#include <didpix/data/group.hpp>
#include <didpix/data/lineage.hpp>
#include <didpix/data/split.hpp>
#include <didpix/data/diff.hpp>

namespace didpix::data {

/// The side tables are immutable once adopted by a Dataset.
struct Tables {
    std::vector<Membership> groups;
    std::vector<Node> nodes;
    std::vector<Edge> edges;
    std::vector<Assignment> assignments;
    std::vector<Partition> partitions;
    std::vector<Relation> hard;
    std::vector<Forbid> banned;
    std::vector<Support> support;
    std::vector<Quota> quotas;
    bool chronological = false;
    Id gap = 0;
};

/// Failure categories for stale or inconsistent change requests.
enum class Rejection {
    stale,
    duplicate,
    missing,
    reused,
    revision,
    document,
    schema,
    protected_partition,
    incomplete,
    auxiliary,
    recovery
};

/// A rejected operation carries the affected key when the fault is local to one sample.
class Rejected : public std::runtime_error {
public:
    explicit Rejected(Rejection reason, std::optional<Key> key = {});
    Rejection reason;
    std::optional<Key> key;
};

class Preview;

/// The complete validated in-memory state. Persistence and acknowledgement are external.
class Dataset {
public:
    /// Validate document heads, retired keys and any supplied side tables as a single state.
    explicit Dataset(Snapshot, Tables = {}, std::vector<Key> retired = {}, Limits = {});
    const Snapshot &snapshot() const &;
    const Snapshot &snapshot() const && = delete;
    const Tables &tables() const &;
    const Tables &tables() const && = delete;

    /// Retired keys are unavailable for assignment to a new identity.
    std::span<const Key> retired() const &;
    std::span<const Key> retired() const && = delete;

private:
    friend class Preview;
    struct State;
    explicit Dataset(std::shared_ptr<const State>);
    std::shared_ptr<const State> state_;
};

/// Missing expected revision creates a new sample. An absent replacement deletes it.
/// Document expectations are exact for the entire touched sample.
struct Write {
    Key key;
    std::optional<Id> expected;
    std::optional<Sample> replacement;
    std::span<const Version> documents;
};

/// Borrowed request against an exact base. Supply complete replacement tables when needed.
struct Proposal {
    Id operation;
    Version expected;
    Manifest next;
    std::span<const Write> writes;
    const Tables *tables = nullptr;
    bool retain_inverse = true;
};

/// Preparation owns all resulting values and never retains the caller's proposal spans.
class Preview {
public:
    /// Pin validated changes without modifying the base or acknowledging a durable save.
    Preview(const Dataset &base, const Proposal &request, Limits = {});

    Id operation() const { return operation_; }

    Version expected() const { return expected_; }

    /// Inspect the proposed result before applying it to the current dataset.
    const Dataset &candidate() const & { return candidate_; }

    const Dataset &candidate() const && = delete;

    /// Inspect only touched records, in stable key order.
    std::span<const Difference> changes() const & { return changes_; }

    std::span<const Difference> changes() const && = delete;

    /// Identify manifest changes independently of per-sample differences.
    Aspects manifest_changes() const { return fields_; }

    /// Separate block sharing and payload copies from directory allocation.
    CopyStats copies() const { return copies_; }

    bool reversible() const { return before_.has_value(); }

    /// Reject a stale base even when a different dataset instance reports the same revision.
    Dataset apply(const Dataset &current, Limits = {}) const;

    /// Restore retained evidence under a fresh revision only while the candidate is current.
    Dataset compensate(const Dataset &current, Id next_revision, Limits = {}) const;

private:
    Id operation_;
    Version expected_;
    std::weak_ptr<const Dataset::State> base_;
    Dataset candidate_;
    std::optional<Dataset> before_;
    std::vector<Difference> changes_;
    Aspects fields_;
    CopyStats copies_;
};

} // namespace didpix::data
