#pragma once

/// @file
/// @brief Typed TensorFlow Example and SequenceExample payloads over checked TFRecord shards.

#include <didpix/fmt/profile.hpp>
#include <didpix/fmt/layout.hpp>
#include <didpix/fmt/loss.hpp>
#include <didpix/fmt/record.hpp>
#include <didpix/io/reader.hpp>
#include <didpix/io/stream.hpp>
#include <didpix/data/sample.hpp>
#include <didpix/geo/boxes.hpp>
#include <didpix/geo/coords.hpp>
#include <map>
#include <variant>

namespace didpix::fmt::tf {

enum class Kind { example, sequence };
using Bytes = std::vector<std::string>;
using Floats = std::vector<float>;
using Integers = std::vector<std::int64_t>;

/// An unset oneof differs from a present typed list with no elements. Bytes
/// are arbitrary octets. No encoding is inferred from a feature name.
using Values = std::variant<std::monostate, Bytes, Floats, Integers>;

struct Example {
    Kind kind;
    std::map<std::string, Values, std::less<>> context = {};
    std::map<std::string, std::vector<Values>, std::less<>> lists = {};
    bool operator==(const Example &) const = default;
};

struct Limits {
    record::Limits shard = {};
    std::size_t keys = 65536;
    std::size_t key_bytes = 4096;
    std::size_t features = 1u << 20;
    std::size_t values = 1u << 24;
    std::size_t chunk = 65536;
};

struct Invalid : std::invalid_argument {
    std::string field;
    std::optional<std::size_t> step;
    Invalid(std::string field, std::optional<std::size_t> step = {});
};

/// Decode a single unframed payload without choosing any feature schema.
[[nodiscard]] Example read(record::Bytes payload, Kind kind, const Limits &limits = {});

/// Serialize a typed Example or SequenceExample payload without record framing.
[[nodiscard]] std::string encode(const Example &example, const Limits &limits = {});
using Receive = std::function<void(const record::Frame &, Example &&)>;

/// Decode each framed payload under the explicitly selected example kind.
[[nodiscard]] record::Summary scan(io::Reader input, record::Compression codec, Kind kind,
                                   const Receive &receive = {}, const Limits &limits = {});

enum class Task { classification, detection, masks, keypoints };
enum class Role {
    encoded,
    locator,
    width,
    height,
    channels,
    dtype,
    classes,
    xmin,
    ymin,
    xmax,
    ymax,
    mask,
    x,
    y,
    visibility,
    time
};

struct Field {
    Role role;
    std::string name;
    bool temporal = false, required = false;

    /// Defaults apply only to missing features. They do not replace empty lists.
    std::optional<Values> fallback = {};
};

struct Schema {
    Kind kind;
    Task task;
    std::string name, version;
    data::Version label_map;
    std::vector<Field> fields;
    std::size_t landmarks = 0;
};

/// Standard image and object feature names. Sequence payloads use temporal
/// images and labels, context dimensions, and explicitly supplied ticks.
[[nodiscard]] Schema standard(Kind kind, Task task, data::Version label_map,
                              std::size_t landmarks = 0);

/// Describe the task and feature layout of this schema.
[[nodiscard]] Profile profile(const Schema &schema);

struct Frame {
    std::optional<std::string_view> encoded = {}, locator = {}, dtype = {};
    std::optional<std::int64_t> width = {}, height = {}, channels = {}, time = {};
    std::span<const std::int64_t> classes = {}, visibility = {};
    std::vector<geo::XYXY> boxes = {};
    std::span<const std::string> masks = {};
    std::vector<geo::Point2> points = {};
    std::vector<Role> defaulted = {};
};

/// Borrow binary data, labels and strings from the immutable example and
/// schema. Keep both alive through use. Coordinates remain normalized.
[[nodiscard]] std::vector<Frame> bind(const Example &example, const Schema &schema,
                                      const Limits &limits = {});
std::vector<Frame> bind(Example &&, const Schema &, const Limits & = {}) = delete;
std::vector<Frame> bind(const Example &, Schema &&, const Limits & = {}) = delete;

/// Scale the frame's box coordinates into image pixels.
[[nodiscard]] std::vector<geo::XYXY> pixels(const Frame &frame);

class Export {
public:
    [[nodiscard]] const Plan &plan() const & noexcept { return plan_; }

    const Plan &plan() const && = delete;

    /// Emit validated examples through the selected record framing and compression.
    [[nodiscard]] record::Summary write(const ExportKey &current, const io::Sink &sink,
                                        std::uint64_t *accepted = nullptr) const;

private:
    friend Export check(std::vector<Example>, const Schema &, record::Compression, ExportKey,
                        std::span<const Finding>, std::span<const Finding>, const Limits &);

    Export(std::vector<Example> rows, Plan plan, record::Compression codec, Limits limits)
        : rows_(std::move(rows)), plan_(std::move(plan)), codec_(codec), limits_(limits) {}

    std::vector<Example> rows_;
    Plan plan_;
    record::Compression codec_;
    Limits limits_;
};

/// Preflight one bounded shard. The mapping revision must match the label map.
[[nodiscard]] Export check(std::vector<Example> rows, const Schema &schema,
                           record::Compression codec, ExportKey key,
                           std::span<const Finding> findings = {},
                           std::span<const Finding> decisions = {}, const Limits &limits = {});

} // namespace didpix::fmt::tf
