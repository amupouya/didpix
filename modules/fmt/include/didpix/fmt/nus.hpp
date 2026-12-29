#pragma once

/// @file
/// @brief nuScenes v1.0 table resolution, sensor-time poses and original point references.

#include <didpix/fmt/profile.hpp>
#include <didpix/fmt/layout.hpp>
#include <didpix/fmt/loss.hpp>
#include <didpix/io/reader.hpp>
#include <didpix/io/stream.hpp>
#include <didpix/data/sample.hpp>
#include <didpix/geo/coords.hpp>
#include <didpix/geo/frames.hpp>
#include <didpix/geo/cuboids.hpp>
#include <memory>
#include <variant>

namespace didpix::fmt::nus {

using Strings = std::vector<std::string>;
enum class Kind {
    scene,
    sample,
    sample_data,
    sensor,
    calibrated_sensor,
    ego_pose,
    instance,
    category,
    sample_annotation,
    attribute,
    visibility,
    log,
    map,
    lidarseg,
    panoptic
};

struct Extensions {
    bool lidarseg = false, panoptic = false;
    bool operator==(const Extensions &) const = default;
};

/// Describe the nuScenes tables enabled by the requested extensions.
[[nodiscard]] Profile profile(Extensions extensions = {});

/// Return the external table name for a supported record kind.
[[nodiscard]] std::string_view name(Kind kind);

struct Limits {
    std::uint64_t bytes = 8ull << 30;
    std::size_t table = 512u << 20;
    std::size_t rows = 1u << 23;
    std::size_t links = 1u << 26;
    std::size_t values = 1u << 26;
    std::size_t field = 1u << 20;
    std::size_t points = 1u << 26;
    std::size_t chunk = 65536;
    std::stop_token stop = {};
};

struct Invalid : std::invalid_argument {
    Kind table;
    std::string token, field;
    Invalid(Kind table, std::string token, std::string field);
};

struct Chain {
    std::string prev, next;
};

struct Scene {
    std::string name, log, first, last;
    std::uint64_t count;
};

struct Sample {
    std::string scene;
    std::int64_t tick;
    Chain chain;
};

struct Data {
    std::string sample, calibration, ego, path, format;
    std::uint64_t width, height;
    std::int64_t tick;
    bool keyframe;
    Chain chain;
};

struct Sensor {
    std::string channel, modality;
};

struct Rigid {
    geo::Vec3 translation;
    geo::Rotation rotation;
};

struct Calibration {
    std::string sensor;
    Rigid local;
    std::optional<std::array<double, 9>> intrinsic;
};

struct Ego {
    std::int64_t tick;
    Rigid world;
};

struct Instance {
    std::string category, first, last;
    std::uint64_t count;
};

struct Category {
    std::string name;
    std::optional<std::uint32_t> index;
};

struct Annotation {
    std::string sample, instance, visibility;
    Strings attributes;
    geo::Cuboid box;
    std::uint64_t lidar_points, radar_points;
    Chain chain;
};

struct Named {
    std::string value;
};

struct Map {
    Strings logs;
    std::string path;
};

struct PointFile {
    std::string observation, path;
};

using Payload = std::variant<Scene, Sample, Data, Sensor, Calibration, Ego, Instance, Category,
                             Annotation, Named, Map, PointFile>;

/// Original row order, unknown members and numeric values are retained.
struct Row {
    Kind kind;
    std::string token;
    Payload payload;
    std::string json;
    std::size_t position;
};

struct Table {
    Kind kind;
    ResourceKey revision;
    io::Reader source;
};

/// Parse one table independently. Foreign keys remain inspectable even
/// when other tables are unavailable. Dataset resolves them in a second phase.
[[nodiscard]] std::vector<Row> read(Table table, const Limits &limits = {});

struct Frames {
    geo::Frame sensor, ego, world;
};

struct Observation {
    std::size_t data, sample, calibration, sensor, ego;
    std::int64_t sample_tick, sensor_tick, pose_tick;
    bool keyframe;
    geo::Pose world;
};

struct Point {
    std::uint64_t original;
    std::size_t category;
    std::optional<std::uint32_t> instance;
};

struct Closure {
    std::vector<std::size_t> rows;

    /// The caller can inspect dependencies before authorizing an expanded selection.
    std::vector<std::size_t> added;
};

namespace detail {
struct Index;
}

/// One immutable, versioned catalogue. Row indices are local to this instance.
class Dataset {
public:
    Dataset(data::Version revision, std::span<const Table> tables, Extensions extensions = {},
            const Limits &limits = {});

    /// Identify the dataset version used to resolve all token references.
    [[nodiscard]] data::Version revision() const;

    /// Report the optional tables enabled for this dataset.
    [[nodiscard]] Extensions extensions() const;

    /// Borrow the indexed rows. Positions are local to this dataset.
    [[nodiscard]] std::span<const Row> rows() const & noexcept;
    std::span<const Row> rows() const && = delete;

    /// Return the pinned source resource when the table is present.
    [[nodiscard]] std::optional<ResourceKey> resource(Kind table) const;

    /// Find a token within its own table namespace.
    [[nodiscard]] std::optional<std::size_t> find(Kind table, std::string_view token) const;

    /// Resolve a sample-data row through its sensor calibration and ego pose.
    [[nodiscard]] Observation observe(std::size_t data, Frames frames) const;

    /// Supply labels in sensor order and the matching original point identities.
    [[nodiscard]] std::vector<Point> points(std::size_t file, std::span<const std::uint32_t> codes,
                                            std::span<const std::uint64_t> original,
                                            const Limits &limits = {}) const;

    /// Close outgoing links, including both directions of temporal chains.
    [[nodiscard]] Closure close(std::span<const std::size_t> selection,
                                const Limits &limits = {}) const;

private:
    std::shared_ptr<const detail::Index> index_;
};

class Export {
public:
    [[nodiscard]] const Plan &plan() const & noexcept { return plan_; }

    const Plan &plan() const && = delete;

    /// Emit a checked table from the selected reference closure.
    [[nodiscard]] std::uint64_t write(const ExportKey &current, Kind table, const io::Sink &sink,
                                      std::uint64_t *accepted = nullptr) const;

private:
    friend Export check(Dataset, std::span<const std::size_t>, ExportKey, std::span<const Finding>,
                        std::span<const Finding>, const Limits &);

    Export(Dataset dataset, std::vector<std::size_t> rows, Plan plan, Limits limits)
        : data_(std::move(dataset)), rows_(std::move(rows)), plan_(std::move(plan)),
          limits_(limits) {}

    Dataset data_;
    std::vector<std::size_t> rows_;
    std::array<std::pair<std::size_t, std::size_t>, std::size_t(Kind::panoptic) + 1> ranges_ = {};
    Plan plan_;
    Limits limits_;
};

/// The selection must already be closed. No unrelated scene is added silently.
[[nodiscard]] Export check(Dataset data, std::span<const std::size_t> selection, ExportKey key,
                           std::span<const Finding> findings = {},
                           std::span<const Finding> decisions = {}, const Limits &limits = {});

} // namespace didpix::fmt::nus
