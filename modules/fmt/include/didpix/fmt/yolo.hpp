#pragma once

/// @file
/// @brief Ultralytics manifests, classification, task binding and explicit label export.

#include <didpix/fmt/profile.hpp>
#include <didpix/fmt/layout.hpp>
#include <didpix/fmt/ids.hpp>
#include <didpix/fmt/loss.hpp>
#include <didpix/fmt/yolo_txt.hpp>
#include <didpix/io/reader.hpp>
#include <didpix/io/stream.hpp>
#include <didpix/ann/schema.hpp>
#include <didpix/ann/object.hpp>
#include <didpix/data/sample.hpp>
#include <didpix/ann/shape.hpp>
#include <didpix/geo/boxes.hpp>
#include <didpix/geo/coords.hpp>
#include <didpix/geo/obb.hpp>
#include <didpix/geo/polys.hpp>
#include <didpix/mask/runs.hpp>

namespace didpix::fmt::yolo {

struct Limits {
    std::size_t bytes = 8u << 20;
    std::size_t scalar = 65536;
    std::size_t entries = 1u << 16;
    std::stop_token stop = {};
};

struct Invalid : std::invalid_argument {
    std::size_t line, column;
    Invalid(std::string message, std::size_t line, std::size_t column);
};

struct Pose {
    std::size_t joints;
    unsigned dimensions;
    std::vector<std::size_t> flip = {};
    bool operator==(const Pose &) const = default;
};

/// Paths are logical references relative to the supplied root. Empty names
/// mean a count-only vocabulary. No synthetic class names are allocated.
struct Manifest {
    std::string root = {};
    std::vector<std::string> train = {}, val = {}, test = {}, names = {};
    std::size_t count = 0;
    std::optional<Pose> pose = {};
    bool operator==(const Manifest &) const = default;
};

/// Read dataset paths, class names and optional pose metadata from the manifest.
[[nodiscard]] Manifest read(io::Reader input, const Limits &limits = {});

/// Serialize a checked manifest in the supported YAML dialect.
[[nodiscard]] std::string write(const Manifest &manifest, const Limits &limits = {});

/// Read the ordered class vocabulary from a text list.
[[nodiscard]] std::vector<std::string> classes(io::Reader input, const Limits &limits = {});

/// Serialize class names in wire-index order.
[[nodiscard]] std::string classes(std::span<const std::string> names, const Limits &limits = {});

/// A list preserves caller order and duplicate memberships.
[[nodiscard]] std::vector<std::string> paths(io::Reader input, const Limits &limits = {});

/// Serialize the supplied path list without discovering files on disk.
[[nodiscard]] std::string paths(std::span<const std::string> paths, const Limits &limits = {});

enum class Task { detect, segment, obb, pose, classify };

/// Describe the selected YOLO task and optional confidence field.
[[nodiscard]] Profile profile(Task task, bool scored = false);

/// Derive the row grammar and keypoint arity from the manifest and task.
[[nodiscard]] yolo_txt::Grammar grammar(const Manifest &manifest, Task task, bool scored = false);

/// Produce structural candidates without guessing the meaning of four pairs.
[[nodiscard]] std::vector<Evidence> probe(std::string_view row, ResourceKey source,
                                          const std::optional<Pose> &pose = {}, bool scored = false,
                                          const yolo_txt::Limits &limits = {});

struct List {
    std::string_view path;
    std::span<const std::string> members;
};
enum class Split { train, val, test };

struct Member {
    Split split;
    std::size_t image;
    std::optional<std::size_t> category = {};
};

struct Inventory {
    std::vector<Member> members;
    std::vector<Association> pairs;
    std::vector<Collision> conflicts;
    std::vector<std::string> unresolved;
};

/// Layout entries, list identifiers and list contents are relative to the
/// already resolved manifest root. Pair paths under the supplied rule.
[[nodiscard]] Inventory prepare(const Layout &layout, const Manifest &manifest, Task task,
                                const PairRule &rule, std::span<const List> lists = {},
                                const LayoutLimits &limits = {});

/// Resolve a classification destination using the explicit class order.
[[nodiscard]] std::string directory(Split split, std::size_t category, const Manifest &manifest,
                                    std::string_view relative);

enum class Issue { none, category, invalid, nonrectangle, topology };

struct Bound {
    std::optional<ann::ClassId> category;
    Issue issue = Issue::none;
    std::optional<geo::OBB> rectangle = {};
};

/// Aligned projection. The original batch retains scores, visibility,
/// vertex offsets and wire positions, including unbound rows. Binding
/// malformed batches requires ordered positions as provided by the reader.
struct Projection {
    std::vector<Bound> rows;
    std::vector<geo::XYXY> boxes;
    std::vector<geo::Point2> points;
};

/// Map normalized rows to image coordinates and resolve class identities.
[[nodiscard]] Projection bind(const yolo_txt::Batch &input, const Classes &classes,
                              geo::Size2 extent, const yolo_txt::Limits &limits = {});

/// Object and shape identities are supplied by the owning document. Pose
/// has two independent attachments, a box and any observed landmarks.
struct Destination {
    ann::ObjectKey object;
    ann::ShapeId shape;
    std::optional<ann::ShapeId> joints = {};
};

struct Document {
    ann::SampleId sample;
    ann::SchemaVersion schema;
    ann::Space space;
    std::uint64_t revision;
    const ann::Skeleton *skeleton = nullptr;
};

struct Imported {
    std::vector<ann::Object> objects;
    std::vector<ann::Attachment> shapes;
};

/// Strict import. Inspect the projection first to recover partial or invalid
/// observations. Unobserved joints stay in the wire batch only.
[[nodiscard]] Imported attach(const yolo_txt::Batch &input, const Classes &classes,
                              geo::Size2 extent, const Document &document,
                              std::span<const Destination> ids,
                              const yolo_txt::Limits &limits = {});

/// Bind a classification member to its schema class and sample identity.
[[nodiscard]] ann::Object classify(const Member &member, const Classes &classes,
                                   ann::SampleId sample, ann::SchemaVersion schema,
                                   ann::ObjectKey id);

/// A row borrows its original geometry. A separate detection proxy must be a
/// caller decision. Pose rows supply a box plus points in topology order.
struct Object {
    Subject subject;
    ann::ClassId category;
    const ann::Geometry &geometry;
    std::optional<geo::XYXY> box = {};
    std::span<const double> third = {};
    std::optional<double> score = {};
    std::optional<bool> crowd = {};
    std::optional<data::Version> identity_map = {};

    /// Explicit non-row losses, for example calibration or depth, for this subject.
    std::span<const Finding> losses = {};
};

/// An immutable check result keeps its prepared rows and exact findings
/// together. A changed revision or an unapproved loss prevents all output.
class Export {
public:
    [[nodiscard]] std::span<const Finding> findings() const & { return findings_; }

    std::span<const Finding> findings() const && = delete;

    /// Resolve the prepared findings against explicit loss decisions.
    [[nodiscard]] Plan check(std::span<const Finding> decisions = {}) const;

    /// Write the prepared rows only after rechecking the export key and decisions.
    [[nodiscard]] std::uint64_t write(const ExportKey &current, const io::Sink &sink,
                                      std::span<const Finding> decisions = {},
                                      const yolo_txt::Limits &limits = {}) const;

private:
    friend Export prepare(ExportKey, yolo_txt::Grammar, std::span<const Object>, const Classes &,
                          geo::Size2, const yolo_txt::Limits &);

    Export(ExportKey key, yolo_txt::Grammar grammar) : key_(std::move(key)), batch_{grammar} {}

    ExportKey key_;
    yolo_txt::Batch batch_;
    std::vector<Finding> findings_;
};

/// Prepare normalized rows and retain evidence of any unrepresentable fields.
[[nodiscard]] Export prepare(ExportKey key, yolo_txt::Grammar grammar,
                             std::span<const Object> objects, const Classes &classes,
                             geo::Size2 extent, const yolo_txt::Limits &limits = {});

} // namespace didpix::fmt::yolo
