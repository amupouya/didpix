#pragma once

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

using Id = std::uint64_t;

struct Key {
    Id dataset;
    ann::SampleId id;
    auto operator<=>(const Key &) const = default;
};

struct Ref {
    Key key;
    Id revision;
    auto operator<=>(const Ref &) const = default;
};

struct Version {
    Id id, revision;
    auto operator<=>(const Version &) const = default;
};

struct Alias {
    std::string_view space, text;
    auto operator<=>(const Alias &) const = default;
};

/// Logical row, live payload and output limits per operation, excluding allocator overhead.
struct Limits {
    static constexpr auto unlimited = std::numeric_limits<std::size_t>::max();
    std::size_t rows = unlimited, bytes = unlimited, output = unlimited;
    std::stop_token stop = {};
    void check(std::size_t count = 0) const;
    void emit(std::size_t count) const;
    void charge(std::size_t &used, std::size_t count, std::size_t width) const;
};

class Cancelled : public std::runtime_error {
public:
    Cancelled() : std::runtime_error("Dataset operation cancelled") {}
};

enum class Availability : std::uint8_t { available, missing, unreadable, unsupported, unknown };

enum class Modality : std::uint8_t { image, video, depth, cloud, mesh, volume, tensor, other };

struct Extent {
    Id width, height, depth = 1;
    bool operator==(const Extent &) const = default;
};

struct Window {
    scene::Time begin, end;
    bool operator==(const Window &) const = default;
};

/// A caller-interned digest in a specified algorithm and normalization profile.
struct Fingerprint {
    Id algorithm, profile, value;
    bool operator==(const Fingerprint &) const = default;
};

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

struct Document {
    Version head;
    ann::SchemaVersion schema;
    ann::Layer layer = ann::Layer::annotation;
    std::optional<Version> review;
    bool operator==(const Document &) const = default;
};

struct Focus {
    Id document;
    ann::ObjectKey object;
    auto operator<=>(const Focus &) const = default;
};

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
    [[nodiscard]] const Slot *role(Id id) const noexcept;
    [[nodiscard]] const Document *document(Id id) const noexcept;
};

/// Optional scalar evidence sorted by exact sample and focus. A missing cell is unknown.
using Value = std::variant<std::monostate, bool, Id, std::int64_t, double, std::string_view>;

struct Subject {
    Ref sample;
    std::optional<Focus> object;
    std::optional<Id> role;
    auto operator<=>(const Subject &) const = default;
};

struct Cell {
    Subject subject;
    Value value;
};

struct Column {
    Version field;
    Id unit;
    Version snapshot;
    std::size_t type;
    std::span<const Cell> cells;
    bool complete = false;
    void validate(Version expected, Limits limits = {}) const;
    [[nodiscard]] Value lookup(Subject key) const;
};

enum class Fault { alias, duplicate, slot, extent, interval, document, coverage, label, offset };

struct Issue {
    std::size_t row;
    Fault fault;
};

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
    explicit Samples(std::span<const Sample> rows, Limits limits = {});
    [[nodiscard]] std::span<const Sample> rows() const &;
    std::span<const Sample> rows() const && = delete;
    [[nodiscard]] const Sample *find(Key key) const &;
    const Sample *find(Key) const && = delete;
    [[nodiscard]] std::vector<Key> resolve(Id dataset, Alias alias, Limits limits = {}) const;
    [[nodiscard]] std::size_t bytes() const noexcept;

private:
    struct Storage;
    std::shared_ptr<const Storage> store_;
};

} // namespace didpix::data
