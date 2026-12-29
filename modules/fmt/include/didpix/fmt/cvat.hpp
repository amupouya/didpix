#pragma once

/// @file
/// @brief CVAT XML 1.1 image and interpolation records, independent of media decoding.

#include <didpix/fmt/profile.hpp>
#include <didpix/fmt/layout.hpp>
#include <didpix/fmt/ids.hpp>
#include <didpix/fmt/loss.hpp>
#include <didpix/fmt/rle.hpp>
#include <didpix/io/reader.hpp>
#include <didpix/io/stream.hpp>
#include <didpix/ann/object.hpp>
#include <didpix/ann/schema.hpp>
#include <didpix/ann/shape.hpp>
#include <didpix/ann/track.hpp>
#include <didpix/ann/visibility.hpp>
#include <didpix/scene/clock.hpp>
#include <didpix/scene/sensor.hpp>
#include <didpix/geo/boxes.hpp>
#include <didpix/geo/coords.hpp>
#include <didpix/geo/obb.hpp>
#include <didpix/geo/polys.hpp>
#include <didpix/mask/dense.hpp>
#include <didpix/mask/runs.hpp>

namespace didpix::fmt::cvat {

using Id = std::uint64_t;
enum class Mode { image, video };
enum class Kind { box, polygon, polyline, points, skeleton, mask, tag, ellipse };

/// Select the XML profile for standalone images or interpolation tracks.
[[nodiscard]] Profile profile(Mode mode);

struct Limits {
    std::uint64_t bytes = 8ull << 30;
    std::size_t records = 1u << 22;
    std::size_t shapes = 1u << 22;
    std::size_t points = 1u << 23;
    std::size_t counts = 1u << 24;
    std::size_t text = 8u << 20;
    std::size_t metadata = 8u << 20;
    std::size_t depth = 64;
    std::size_t attributes = 1u << 22;
    std::size_t chunk = 65536;
    std::stop_token stop = {};
};

struct Invalid : std::invalid_argument {
    std::string field;
    std::uint64_t line, record;
    Invalid(std::string field, std::uint64_t line = 0, std::uint64_t record = 0);
};

using Fields = std::vector<std::pair<std::string, std::string>>;

struct Rule {
    std::string label, name;
    bool mutable_value;
    bool operator==(const Rule &) const = default;
};

/// Keep all authored task/project metadata, including uninterpreted UI
/// choices, alongside the typed fields relevant to this format.
struct Header {
    Mode mode;
    std::string metadata;
    std::optional<Id> task = {};
    std::optional<mask::Shape> original = {};
    std::vector<Rule> rules = {};
};

struct Mask {
    mask::Window crop;
    rle::Counts counts;
};

struct Ellipse {
    geo::Point2 center, right_top;
};

using Points = std::vector<geo::Point2>;
using Geometry = std::variant<std::monostate, geo::XYXY, Points, Mask, Ellipse>;

/// A skeleton owns point observations. Optional flags distinguish missing
/// evidence from an explicit zero. Rotations retain the wire value in degrees.
struct Shape {
    Kind kind;
    std::string label;
    Geometry geometry = {};
    std::optional<Id> frame = {}, group = {};
    std::optional<bool> outside = {}, occluded = {}, keyframe = {};
    std::optional<std::int64_t> z = {};
    std::optional<double> rotation = {};
    std::optional<std::string> source = {};
    Fields attributes = {}, extra = {};
    std::vector<Shape> elements = {};
};

struct Image {
    Id id;
    std::string name;
    mask::Shape extent;
    std::vector<Shape> shapes = {};
    Fields extra = {};
};

/// Track keys are ordered by strictly increasing frame ordinal.
struct Track {
    Id id;
    std::string label;
    std::vector<Shape> keys;
    std::optional<Id> group = {};
    std::optional<std::string> source = {};
    Fields attributes = {}, extra = {};
};

using Record = std::variant<Image, Track>;

struct Document {
    Header header;
    std::vector<Record> records = {};
};

/// Shape counts include skeleton elements, charged individually to the limit.
struct Report {
    Header header;
    std::size_t records = 0, shapes = 0, points = 0, counts = 0;
};

/// Scan retains only the current image or track and bounded identity tables.
/// The receiver owns each delivered record, including retained XML attributes.
using Receive = std::function<void(const Header &, Record &&)>;

/// Stream records and accumulate structural evidence without retaining the document.
[[nodiscard]] Report scan(io::Reader input, const Receive &receive = {}, const Limits &limits = {});

/// Own all parsed records and metadata for subsequent editing or export.
[[nodiscard]] Document read(io::Reader input, const Limits &limits = {});

/// Collect structural evidence for the supported CVAT modes.
[[nodiscard]] std::vector<Evidence> probe(io::Reader input, ResourceKey source,
                                          const Limits &limits = {});

/// Interpret the metadata fragment with the supplied fallback mode.
[[nodiscard]] Header header(std::string_view metadata, Mode fallback, const Limits &limits = {});

/// A lookup reports only authored observations. It never interpolates.
enum class State { gap, barrier, observation };

struct Observation {
    State state;
    std::optional<std::size_t> index;
};

/// Look up an authored frame without synthesizing an interpolated shape.
[[nodiscard]] Observation lookup(const Track &track, Id frame);

/// Explicit element labels are matched to point order through the supplied
/// landmark IDs. A multi-point observation needs one ID per point.
[[nodiscard]] ann::Geometry geometry(const Shape &shape, mask::Shape extent,
                                     std::span<const ann::LandmarkId> landmarks = {},
                                     const Limits &limits = {});

struct Frame {
    Id ordinal;
    scene::Source source;
    ann::Instant at;
    std::int64_t tick;
    ann::ShapeId shape;
    std::uint64_t revision;
    ann::Space space;
};

/// Attach a single sensor's versioned observations. The caller supplies
/// exact ordinal-to-time bindings. The ordinal is never used as a clock.
[[nodiscard]] ann::Track bind(const Track &track, const Ids &identities, const Scope &scope,
                              ann::ObjectKey object, mask::Shape extent,
                              std::span<const Frame> frames,
                              std::span<const ann::LandmarkId> landmarks = {},
                              const Limits &limits = {});

class Export {
public:
    [[nodiscard]] const Plan &plan() const & noexcept { return plan_; }

    const Plan &plan() const && = delete;

    /// Stream the checked XML after verifying the current export revision.
    [[nodiscard]] std::uint64_t write(const ExportKey &current, const io::Sink &sink,
                                      std::uint64_t *accepted = nullptr) const;

private:
    friend Export check(Document, ExportKey, std::span<const Finding>, std::span<const Finding>,
                        const Limits &);

    Export(Document document, Plan plan, Limits limits)
        : data_(std::move(document)), plan_(std::move(plan)), limits_(limits) {}

    Document data_;
    Plan plan_;
    Limits limits_;
};

/// Validate the document, references and loss decisions before exposing a writer.
[[nodiscard]] Export check(Document document, ExportKey key, std::span<const Finding> findings = {},
                           std::span<const Finding> decisions = {}, const Limits &limits = {});

} // namespace didpix::fmt::cvat
