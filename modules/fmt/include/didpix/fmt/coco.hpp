#pragma once

/// @file
/// @brief COCO dataset and result profiles with versioned, selective access.

#include <didpix/fmt/profile.hpp>
#include <didpix/fmt/layout.hpp>
#include <didpix/fmt/ids.hpp>
#include <didpix/fmt/loss.hpp>
#include <didpix/fmt/rle.hpp>
#include <didpix/io/range.hpp>
#include <didpix/io/reader.hpp>
#include <didpix/io/stream.hpp>
#include <didpix/data/sample.hpp>
#include <didpix/ann/object.hpp>
#include <didpix/ann/schema.hpp>
#include <didpix/ann/shape.hpp>
#include <didpix/geo/boxes.hpp>
#include <didpix/geo/coords.hpp>
#include <didpix/geo/polys.hpp>
#include <didpix/mask/dense.hpp>
#include <didpix/mask/runs.hpp>
#include <didpix/mask/measure.hpp>
#include <functional>
#include <memory>
#include <variant>

namespace didpix::fmt::coco {

using Id = std::uint64_t;

/// The first three tasks describe datasets. Prediction arrays use an external catalog.
enum class Task { instances, keypoints, panoptic, boxes, masks, poses };
enum class Table { images, categories, licenses, annotations, metadata };

/// Return the wire dialect, coordinate convention and required side inputs.
[[nodiscard]] Profile profile(Task task);

/// Independent input, indexing, per-record and batch budgets.
struct Limits {
    std::uint64_t bytes = 16ull << 30;
    std::uint64_t pixels = 1ull << 32;
    std::size_t rows = 1u << 24;
    std::size_t index = 512u << 20;

    std::size_t record = 32u << 20;
    std::size_t token = 16u << 20;
    std::size_t depth = 64;
    std::size_t values = 1u << 22;
    std::size_t extensions = 4u << 20;

    std::size_t vertices = 1u << 22;
    std::size_t segments = 1u << 20;
    std::size_t runs = 1u << 24;

    std::size_t chunk = 65536;
    std::size_t batch = 64u << 20;
    std::stop_token stop = {};
};

enum class Fault {
    syntax,
    duplicate,
    missing,
    type,
    range,
    dangling,
    task,
    shape,
    area,
    bounds,
    unknown_segment,
    empty_segment,
    overlap
};

/// The byte offset is relative to the selected reader window.
struct Invalid : std::invalid_argument {
    Fault fault;
    std::string field;
    ResourceKey source;
    std::uint64_t offset;
    std::optional<Id> entity;
    Invalid(Fault fault, std::string path, ResourceKey source = {}, std::uint64_t offset = 0,
            std::optional<Id> id = {});
};

/// Extra JSON values retain their types, including null and nested arrays.
struct Field {
    std::string name, json;
    bool operator==(const Field &) const = default;
};

using Fields = std::vector<Field>;

struct Segment {
    Id id, category;
    std::uint64_t area;
    geo::XYWH box;
    bool crowd;
    Fields extra = {};
};

struct Panoptic {
    Id image;
    std::string file;
    std::vector<Segment> segments;
    Fields extra = {};
};

/// The caller supplies one complete packed RGB row on each invocation.
/// Rows are in stored order, with no EXIF orientation or palette conversion.
using ReadRGB = std::function<void(std::uint32_t, std::span<std::uint8_t>)>;
using WriteRGB = std::function<void(std::uint32_t, std::span<const std::uint8_t>)>;

/// Return one mask per descriptor, in the original order. Zero means void.
[[nodiscard]] std::vector<mask::Runs> decode(mask::Shape shape, std::span<const Segment> segments,
                                             const ReadRGB &read, const Limits &limits = {});

/// Verify IDs, shape, occupied bounds, area and disjointness before delivery.
void verify(mask::Shape shape, std::span<const Segment> segments, std::span<const mask::Runs> masks,
            const Limits &limits = {});

/// Write RGB scanlines in order after validating every segment and overlap.
void encode(mask::Shape shape, std::span<const Segment> segments, std::span<const mask::Runs> masks,
            const WriteRGB &write, const Limits &limits = {});

/// A result array relies on an explicit versioned image and class catalog.
struct ImageRef {
    Id id;
    mask::Shape shape;
};

struct CategoryRef {
    Id id;
    std::size_t joints = 0;
};

struct Catalog {
    ResourceKey revision;
    std::vector<ImageRef> images;
    std::vector<CategoryRef> categories;
};

/// Position in the original document plus links needed before decoding the row.
struct Row {
    Table table;
    io::Range range;
    std::optional<Id> id = {}, image = {}, category = {}, license = {};
    std::string name = {};
};

/// The index owns identifiers and ranges only. Readers passed to decode
/// functions must expose the same immutable resource from the same origin.
class Index {
public:
    Index(io::Reader input, ResourceKey revision, Task task, const Catalog *external = nullptr,
          const Limits &limits = {});

    [[nodiscard]] Task task() const noexcept { return task_; }

    [[nodiscard]] ResourceKey revision() const noexcept { return revision_; }

    [[nodiscard]] std::uint64_t bytes() const noexcept { return bytes_; }

    [[nodiscard]] const Catalog &catalog() const & noexcept { return catalog_; }

    const Catalog &catalog() const && = delete;

    [[nodiscard]] std::span<const Row> rows() const & noexcept { return rows_; }

    std::span<const Row> rows() const && = delete;

    /// Return annotation row indices in physical order for one image.
    [[nodiscard]] std::span<const std::size_t> select(Id image) const &;
    std::span<const std::size_t> select(Id) const && = delete;

    /// Resolve an image ID in the indexed catalog. Unknown IDs throw out_of_range.
    [[nodiscard]] const ImageRef &image(Id id) const &;
    const ImageRef &image(Id) const && = delete;

    /// Physical image record in a dataset. External result catalogs have no image rows.
    [[nodiscard]] std::size_t image_row(Id id) const;

    /// Resolve a category ID in the indexed catalog. Unknown IDs throw out_of_range.
    [[nodiscard]] const CategoryRef &category(Id id) const &;
    const CategoryRef &category(Id) const && = delete;

private:
    Task task_;
    ResourceKey revision_;
    std::uint64_t bytes_;
    Catalog catalog_;
    std::vector<Row> rows_;
    std::vector<std::size_t> annotations_, image_rows_;
};

/// Inspect an envelope and structural evidence within a byte budget. The
/// absence of a matching field in an incomplete prefix is not a contradiction.
[[nodiscard]] std::vector<Evidence> probe(io::Reader input, ResourceKey source,
                                          const Limits &limits = {});

struct Image {
    Id id;
    std::string file;
    mask::Shape shape;
    std::optional<Id> license = {};
    Fields extra = {};
};

struct Category {
    Id id;
    std::string name;
    std::vector<std::string> landmarks = {};

    /// COCO skeleton indices start at one.
    std::vector<std::array<std::size_t, 2>> skeleton = {};
    Fields extra = {};
};

struct License {
    Id id;
    std::string name, url;
    Fields extra = {};
};

struct Rle {
    mask::Shape shape;
    std::variant<rle::Counts, std::string> counts;
    Fields extra = {};
};

/// Polygon parts are independent shells. They do not encode holes.
using Parts = std::vector<geo::Ring>;
using Segmentation = std::variant<std::monostate, Parts, Rle>;

struct Keypoint {
    geo::Point2 point;
    double third;
};

/// For keypoint labels third is a visibility code. Results retain the
/// author's third value without interpreting it as an observation.
struct Annotation {
    Id image, category;
    std::optional<Id> id = {};
    std::optional<geo::XYWH> box = {};
    std::optional<double> area = {}, score = {};
    std::optional<bool> crowd = {};
    Segmentation segmentation = {};
    std::vector<Keypoint> points = {};
    std::optional<std::size_t> visible = {};
    Fields extra = {};
};

using Record = std::variant<Image, Category, License, Annotation, Panoptic, Field>;

struct Item {
    std::size_t row;
    Record record;
};

/// Read exactly one indexed record or stream bounded, borrowed batches.
/// The callback may retain an owned copy, never the temporary span.
[[nodiscard]] Record read(const Index &index, io::Reader input, ResourceKey revision,
                          std::size_t row, const Limits &limits = {});
using Receive = std::function<void(std::span<const Item>)>;

/// Deliver all rows in physical order, limiting both item count and batch bytes.
void scan(const Index &index, io::Reader input, ResourceKey revision, std::size_t capacity,
          const Receive &receive, const Limits &limits = {});

/// Validate the selection before delivering rows in the caller's requested order.
void scan(const Index &index, io::Reader input, ResourceKey revision,
          std::span<const std::size_t> rows, std::size_t capacity, const Receive &receive,
          const Limits &limits = {});

/// Bind an index to one immutable input revision. A memory source stays
/// borrowed. Files up to resident_bytes are read once and shared by copies.
/// Larger files stay open for bounded positional access. Zero disables retention.
/// The retention budget is independent of the logical index and batch limits.
class Document {
public:
    Document(io::Reader input, ResourceKey revision, Task task, const Catalog *external = nullptr,
             Limits limits = {}, std::size_t resident_bytes = 8u << 20);

    [[nodiscard]] const Index &index() const & noexcept { return index_; }

    const Index &index() const && = delete;

    /// True for both borrowed input and a retained file. Indexed reads then
    /// require no file access, even when a selection jumps between rows.
    [[nodiscard]] bool resident() const noexcept { return reader_.borrowed().has_value(); }

    [[nodiscard]] std::size_t retained_bytes() const noexcept {
        return storage_ ? storage_->size() : 0;
    }

    [[nodiscard]] Record read(std::size_t row) const;

    /// Decode only the requested table in physical order. Rows keep their original
    /// index. File inputs share bounded read-ahead across batches and image IDs.
    void scan_table(Table table, std::size_t capacity, const Receive &receive,
                    std::stop_token stop = {}) const;

    void scan(std::span<const std::size_t> rows, std::size_t capacity, const Receive &receive,
              std::stop_token stop = {}) const;

private:
    Limits limits_;
    std::shared_ptr<const std::vector<std::byte>> storage_;
    io::Reader reader_;
    Index index_;
};

/// Expand either representation of column-major COCO counts into native runs.
[[nodiscard]] mask::Runs unpack(const Rle &rle, const rle::Limits &limits = {});

/// The caller owns cross-format identity policy. Supply one ID per authored
/// polygon part, one for an RLE, and independent box and landmark identities.
struct Destination {
    Id image, category;
    ann::ClassId label;
    ann::ObjectKey object;
    ann::SampleId sample;
    ann::SchemaVersion schema;
    ann::Space space;
    std::uint64_t revision;
    std::optional<ann::ShapeId> box = {}, joints = {};
    std::span<const ann::ShapeId> regions = {};
    const ann::Skeleton *skeleton = nullptr;
};

struct Imported {
    ann::Object object;
    std::vector<ann::Attachment> shapes;
};

/// Bind one annotation to the supplied object and independent shape identities.
[[nodiscard]] Imported attach(const Annotation &source, Task task, const Destination &destination,
                              const Limits &limits = {});

/// Verify the segment mask before binding its region and box to the destination.
[[nodiscard]] Imported attach(Id image, const Segment &segment, mask::Runs cells,
                              const Destination &destination, const Limits &limits = {});

/// Produce either packed or plain column-major RLE from the native mask.
[[nodiscard]] Rle pack(const mask::Runs &mask, bool compressed = true,
                       const rle::Limits &limits = {});

/// Fully typed wire data. A result list contains only annotations. Metadata
/// holds additional root fields such as info and retains their JSON types.
struct Dataset {
    Task task;
    std::vector<Image> images = {};
    std::vector<Category> categories = {};
    std::vector<License> licenses = {};
    std::vector<Annotation> annotations = {};
    std::vector<Panoptic> panoptic = {};
    Fields metadata = {};
};

struct Sidecar {
    Id image;
    std::span<const mask::Runs> masks;
};

/// The caller supplies verified resources in separate image and mask roots.
/// They can have identical file names without being the same asset.
struct Resources {
    const Layout *images = nullptr;
    const Layout *labels = nullptr;
    std::span<const Sidecar> panoptic = {};
    const Catalog *catalog = nullptr;
};

/// Own the validated tables so the write cannot substitute unrelated data.
/// The export key pins external resources, the catalog and all policy inputs.
class Export {
public:
    [[nodiscard]] const Plan &plan() const & noexcept { return plan_; }

    const Plan &plan() const && = delete;

    /// Sink errors propagate with the accepted prefix in the optional counter.
    [[nodiscard]] std::uint64_t write(const ExportKey &current, const io::Sink &sink,
                                      std::uint64_t *accepted = nullptr) const;

private:
    friend Export check(Dataset, const Resources &, ExportKey, std::span<const Finding>,
                        std::span<const Finding>, const Limits &);

    Export(Dataset data, Plan plan, Limits limits)
        : data_(std::move(data)), plan_(std::move(plan)), limits_(limits) {}

    Dataset data_;
    Plan plan_;
    Limits limits_;
};

/// Validate every table, extension and output reference before delivery.
/// Pass an rvalue to transfer the dataset without copying its geometry.
[[nodiscard]] Export check(Dataset dataset, const Resources &resources, ExportKey key,
                           std::span<const Finding> findings = {},
                           std::span<const Finding> decisions = {}, const Limits &limits = {});

} // namespace didpix::fmt::coco
