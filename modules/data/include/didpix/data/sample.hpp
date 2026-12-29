#pragma once

/// @file
/// @brief Stable sample identities, borrowed projections and owned metadata batches.

#include <didpix/ann/object.hpp>
#include <didpix/ann/schema.hpp>
#include <didpix/ann/coverage.hpp>
#include <didpix/scene/clock.hpp>
#include <didpix/scene/sensor.hpp>
#include <compare>
#include <limits>
#include <memory>
#include <optional>
#include <span>
#include <stdexcept>
#include <stop_token>
#include <string_view>
#include <vector>
#include <variant>

namespace didpix::data {

/// Numeric identity within its owning dataset or evidence table. Zero is a valid ID.
using Id = std::uint64_t;

/// Dataset-qualified identity, independent of file names and row positions.
struct Key {
    Id dataset;
    ann::SampleId id;
    auto operator<=>(const Key &) const = default;
};

/// Pin one revision of a logical sample.
struct Ref {
    Key key;
    Id revision;
    auto operator<=>(const Ref &) const = default;
};

/// A revision of a named resource such as a schema, asset or document.
struct Version {
    Id id, revision;
    auto operator<=>(const Version &) const = default;
};

/// External identifier with a namespace. Text is preserved byte for byte.
struct Alias {
    std::string_view space, text;
    auto operator<=>(const Alias &) const = default;
};

/// Logical row, live payload and output limits per operation, excluding allocator overhead.
struct Limits {
    static constexpr auto unlimited = std::numeric_limits<std::size_t>::max();
    std::size_t rows = unlimited, bytes = unlimited, output = unlimited;
    std::stop_token stop = {};

    /// Throw Cancelled on a stop request or std::length_error above the input row limit.
    void check(std::size_t count = 0) const;

    /// Check the output limit independently of the number of inputs inspected.
    void emit(std::size_t count) const;

    /// Add a logical payload to the running total with checked multiplication and addition.
    void charge(std::size_t &used, std::size_t count, std::size_t width) const;
};

/// The caller requested cancellation at an operation checkpoint.
class Cancelled : public std::runtime_error {
public:
    Cancelled() : std::runtime_error("Dataset operation cancelled") {}
};

/// A missing observation and an available but unreadable asset require different handling.
enum class Availability : std::uint8_t { available, missing, unreadable, unsupported, unknown };

/// Interpretation of one media slot without decoding its payload.
enum class Modality : std::uint8_t { image, video, depth, cloud, mesh, volume, tensor, other };

/// Logical sample dimensions. Two-dimensional images have depth one.
struct Extent {
    Id width, height, depth = 1;
    bool operator==(const Extent &) const = default;
};

/// Half-open interval in the slot's declared time base.
struct Window {
    scene::Time begin, end;
    bool operator==(const Window &) const = default;
};

/// A caller-interned digest in a specified algorithm and normalization profile.
struct Fingerprint {
    Id algorithm, profile, value;
    bool operator==(const Fingerprint &) const = default;
};

/// One expected view or stream. Keep its role even when no observation arrived.
struct Slot {
    Id role;
    Modality modality = Modality::image;
    Availability state = Availability::unknown;
    std::optional<Version> asset;
    std::optional<Id> stream, frame;
    std::optional<Extent> extent;
    std::optional<Window> interval;
    std::optional<scene::Source> source;
    std::optional<Id> segment, timebase, coordinates;
    std::optional<scene::Time> tick, time;
    std::optional<Version> calibration, sync, elements, units;
    std::optional<Fingerprint> encoded, pixels;
    bool operator==(const Slot &) const = default;
};

/// Pin annotation, schema and review evidence independently of the media revision.
struct Document {
    Version head;
    ann::SchemaVersion schema;
    ann::Layer layer = ann::Layer::annotation;
    std::optional<Version> review;
    bool operator==(const Document &) const = default;
};

/// Object versions are meaningful only within their owning document.
struct Focus {
    Id document;
    ann::ObjectKey object;
    auto operator<=>(const Focus &) const = default;
};

/// A single class assignment. Several assignments can refer to the same object.
struct Label {
    Focus focus;
    ann::ClassId label;
    bool uncertain = false;
    bool operator==(const Label &) const = default;
};

/// A scoped projection of existing annotation evidence. Never certifies a negative.
struct Coverage {
    Id document;
    ann::LabelFile file;
    ann::Examination state;
    std::optional<Version> scope;
    bool ignored = false;
    bool operator==(const Coverage &) const = default;
};

/// Borrowed record. Every variable-length field lives only as long as its owner.
/// Metadata and geometry refer to independently versioned evidence.
struct Sample {
    Ref ref;
    std::optional<Alias> alias;
    std::string_view locator;
    std::span<const Slot> slots;
    std::span<const Document> documents;
    std::span<const Label> labels;
    std::span<const Coverage> coverage;
    std::optional<Version> metadata, geometry;
    bool synthetic = false, quarantined = false, labels_complete = false;

    /// Borrow the slot for this role, or return null if the role was never declared.
    [[nodiscard]] const Slot *role(Id id) const noexcept;

    /// Find a document by identity, regardless of its current head revision.
    [[nodiscard]] const Document *document(Id id) const noexcept;
};

/// Optional scalar evidence sorted by exact sample and focus. A missing cell is unknown.
using Value = std::variant<std::monostate, bool, Id, std::int64_t, double, std::string_view>;

/// The exact sample, optionally narrowed to an object or sensor role.
struct Subject {
    Ref sample;
    std::optional<Focus> object;
    std::optional<Id> role;
    auto operator<=>(const Subject &) const = default;
};

/// One scalar observation at a versioned subject.
struct Cell {
    Subject subject;
    Value value;
};

/// Borrowed sparse column. Cells must be strictly ordered by subject without duplicates.
struct Column {
    Version field;
    Id unit;
    Version snapshot;
    std::size_t type;
    std::span<const Cell> cells;
    bool complete = false;

    /// Check the snapshot, cell ordering, declared variant type and finite real values.
    void validate(Version expected, Limits limits = {}) const;

    /// Search a validated column. Missing subjects yield std::monostate.
    [[nodiscard]] Value lookup(Subject key) const;
};

/// Structural failure detected while inspecting a borrowed batch.
enum class Fault { alias, duplicate, slot, extent, interval, document, coverage, label, offset };

/// Original input ordinal and the first reported fault for that row.
struct Issue {
    std::size_t row;
    Fault fault;
};

/// Totals include invalid rows beyond the diagnostic output limit.
struct Inspection {
    std::size_t examined = 0, invalid = 0;
    std::vector<Issue> issues;

    [[nodiscard]] bool valid() const noexcept { return !invalid; }
};

/// Inspect malformed rows independently. At most one diagnostic per bad row.
[[nodiscard]] Inspection inspect(std::span<const Sample> rows, Limits limits = {},
                                 bool check_keys = true);

/// Validate a column of offsets before forming any subspans.
void validate_offsets(std::span<const std::size_t> offsets, std::size_t count);

/// Immutable packed batch. Lookups and returned borrowed records share this lifetime.
class Samples {
public:
    /// Copy variable-length fields into stable pools and reject duplicate sample keys.
    explicit Samples(std::span<const Sample> rows, Limits limits = {});

    /// Iterate in original input order, independent of the lookup index.
    [[nodiscard]] std::span<const Sample> rows() const &;
    std::span<const Sample> rows() const && = delete;

    /// Return null if this batch has no record for the qualified key.
    [[nodiscard]] const Sample *find(Key key) const &;
    const Sample *find(Key) const && = delete;

    /// Return every matching key in ID order so callers can detect ambiguous aliases.
    [[nodiscard]] std::vector<Key> resolve(Id dataset, Alias alias, Limits limits = {}) const;

    /// Logical storage charge for the packed batch and its indexes.
    [[nodiscard]] std::size_t bytes() const noexcept;

private:
    struct Storage;
    std::shared_ptr<const Storage> store_;
};

} // namespace didpix::data
