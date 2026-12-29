#pragma once

/// @file
/// @brief Immutable dataset manifests, indexed pages and copy-on-write updates.

#include <didpix/data/sample.hpp>

namespace didpix::data {

/// Pin dataset membership and the revisions of independently owned side tables.
struct Manifest {
    Version version;
    std::vector<Version> parents;
    std::optional<Version> schema, classes, groups, lineage, partitions;
    bool complete = true;
    bool operator==(const Manifest &) const = default;
};

/// Only a complete snapshot can prove that a key is absent.
enum class Presence { present, absent, unknown };

/// One result per requested key, including duplicates and missing keys.
struct Lookup {
    Presence state;
    std::optional<Ref> ref;
};

/// Identity omits payloads. Metadata omits label and coverage rows.
enum class Projection { identity, metadata, full };

/// Resume strictly after the last returned key on the same version and projection.
struct Cursor {
    Version snapshot;
    Projection projection;
    Key last;
};

/// A page pins the blocks it references even if the snapshot goes out of scope.
struct Page {
    std::vector<Samples> owners;
    std::vector<Sample> rows;
    std::optional<Cursor> next;
    bool complete;
};

/// Low-level sorted block replacement. Dataset policy and conflict handling belong to change.
struct Patch {
    Key key;
    std::optional<Sample> replacement;
};

/// Shared blocks incur no row copies. Directory storage is charged separately.
struct CopyStats {
    std::size_t shared = 0, rebuilt = 0, copied_rows = 0, copied_bytes = 0, directory_bytes = 0;
};

/// Sorted immutable blocks with a compact directory of first keys and row offsets.
class Snapshot {
public:
    /// Adopt already sorted consecutive batches without copying their metadata.
    static Snapshot from_blocks(Manifest manifest, std::span<const Samples> batches,
                                Limits limits = {});

    /// Own the input records, sorting unsorted keys once. Block size must be nonzero.
    explicit Snapshot(Manifest manifest, std::span<const Sample> rows,
                      std::size_t block_size = 1024, Limits limits = {});

    /// Borrow the immutable manifest, including its parents and evidence revisions.
    [[nodiscard]] const Manifest &manifest() const &;
    const Manifest &manifest() const && = delete;

    /// Identify the exact dataset revision against which cursors are checked.
    [[nodiscard]] Version version() const;

    /// Count the rows in this snapshot, including quarantined samples.
    [[nodiscard]] std::size_t size() const;

    /// Logical size of all referenced blocks, including those shared with older snapshots.
    [[nodiscard]] std::size_t bytes() const;

    /// Count the storage blocks available for direct iteration.
    [[nodiscard]] std::size_t blocks() const;

    /// Borrow an indexed block. Out-of-range positions throw std::out_of_range.
    [[nodiscard]] const Samples &block(std::size_t index) const &;
    const Samples &block(std::size_t) const && = delete;

    /// A null result on a partial snapshot is inconclusive. Use lookup for explicit status.
    [[nodiscard]] const Sample *find(Key k) const &;
    const Sample *find(Key) const && = delete;

    /// Preserve input order and distinguish unknown membership from confirmed absence.
    [[nodiscard]] std::vector<Lookup> lookup(std::span<const Key> keys, Limits limits = {}) const;

    /// Return the position of the first row whose key is at least k.
    [[nodiscard]] std::size_t lower_bound(Key k) const;

    /// Borrow by sorted ordinal. Ordinals are local to this snapshot.
    [[nodiscard]] const Sample &at(std::size_t ordinal) const &;
    const Sample &at(std::size_t) const && = delete;

    /// Read up to count records. A cursor from a different projection or revision is invalid.
    [[nodiscard]] Page page(std::size_t count, Projection projection = Projection::full,
                            std::optional<Cursor> after = {}, Limits limits = {}) const;

    /// Apply sorted, unique replacements to a child manifest and share unaffected blocks.
    [[nodiscard]] Snapshot derive(Manifest next, std::span<const Patch> sorted, CopyStats &stats,
                                  Limits limits = {}) const;

private:
    struct Index;
    explicit Snapshot(std::shared_ptr<const Index> index);
    std::shared_ptr<const Index> index_;
};

} // namespace didpix::data
