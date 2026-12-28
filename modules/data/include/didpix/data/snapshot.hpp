#pragma once

#include <didpix/data/sample.hpp>

namespace didpix::data {

struct Manifest {
    Version version;
    std::vector<Version> parents;
    std::optional<Version> schema, classes, groups, lineage, partitions;
    bool complete = true;
    bool operator==(const Manifest &) const = default;
};

enum class Presence { present, absent, unknown };

struct Lookup {
    Presence state;
    std::optional<Ref> ref;
};

enum class Projection { identity, metadata, full };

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

struct CopyStats {
    std::size_t shared = 0, rebuilt = 0, copied_rows = 0, copied_bytes = 0, directory_bytes = 0;
};

class Snapshot {
public:
    /// Adopt already sorted consecutive batches without copying their metadata.
    static Snapshot from_blocks(Manifest manifest, std::span<const Samples> batches,
                                Limits limits = {});
    explicit Snapshot(Manifest manifest, std::span<const Sample> rows,
                      std::size_t block_size = 1024, Limits limits = {});
    [[nodiscard]] const Manifest &manifest() const &;
    const Manifest &manifest() const && = delete;
    [[nodiscard]] Version version() const;
    [[nodiscard]] std::size_t size() const;
    [[nodiscard]] std::size_t bytes() const;
    [[nodiscard]] std::size_t blocks() const;
    [[nodiscard]] const Samples &block(std::size_t index) const &;
    const Samples &block(std::size_t) const && = delete;
    [[nodiscard]] const Sample *find(Key k) const &;
    const Sample *find(Key) const && = delete;
    [[nodiscard]] std::vector<Lookup> lookup(std::span<const Key> keys, Limits limits = {}) const;

    /// Return the position of the first row whose key is at least k.
    [[nodiscard]] std::size_t lower_bound(Key k) const;
    [[nodiscard]] const Sample &at(std::size_t ordinal) const &;
    const Sample &at(std::size_t) const && = delete;
    [[nodiscard]] Page page(std::size_t count, Projection projection = Projection::full,
                            std::optional<Cursor> after = {}, Limits limits = {}) const;
    [[nodiscard]] Snapshot derive(Manifest next, std::span<const Patch> sorted, CopyStats &stats,
                                  Limits limits = {}) const;

private:
    struct Index;
    explicit Snapshot(std::shared_ptr<const Index> index);
    std::shared_ptr<const Index> index_;
};

} // namespace didpix::data
