#pragma once

/// @file
/// @brief KITTI object and tracking labels in the rectified camera convention.

#include <didpix/fmt/profile.hpp>
#include <didpix/fmt/layout.hpp>
#include <didpix/fmt/loss.hpp>
#include <didpix/io/reader.hpp>
#include <didpix/io/stream.hpp>
#include <didpix/geo/boxes.hpp>
#include <didpix/geo/coords.hpp>
#include <didpix/geo/cuboids.hpp>
#include <didpix/geo/frames.hpp>

namespace didpix::fmt::kitti {

enum class Mode { object, tracking };

/// One file per frame in object mode, one per sequence in tracking mode.
struct File {
    Mode mode;
    std::uint64_t id;
    bool operator==(const File &) const = default;
};

struct Limits {
    std::uint64_t bytes = 512u << 20;
    std::size_t rows = 1u << 23;
    std::size_t line = 65536;
    std::size_t chunk = 65536;
    std::stop_token stop = {};
};

struct Invalid : std::invalid_argument {
    std::string field;
    std::size_t line;
    Invalid(std::string field, std::size_t line = 0);
};

/// Select the object or tracking row grammar and its calibration convention.
[[nodiscard]] Profile profile(Mode mode);

struct Dimensions {
    double height, width, length;
    bool operator==(const Dimensions &) const = default;
};

/// Preserve the original numbers, including partial BEV evidence and
/// unavailable -1 dimensions, -1000 locations and -10 angles.
struct Row {
    std::uint64_t frame;
    std::optional<std::int64_t> track;
    std::string label;
    double truncated;
    int occluded;
    double alpha;
    geo::XYXY pixels;
    Dimensions dimensions;
    geo::Point3 bottom;
    double yaw;
    std::optional<double> score = {};

    [[nodiscard]] bool ignored() const noexcept { return label == "DontCare"; }

    bool operator==(const Row &) const = default;
};

struct Labels {
    File file;
    std::vector<Row> rows;
};

using Receive = std::function<void(std::size_t, Row &&)>;

/// Validate and deliver rows in file order with the supplied frame or sequence ID.
[[nodiscard]] std::size_t scan(io::Reader input, File file, const Receive &receive = {},
                               const Limits &limits = {});

/// Retain the validated labels, including ignored rows and unavailable dimensions.
[[nodiscard]] Labels read(io::Reader input, File file, const Limits &limits = {});

/// Local axes are length, height, width. Positive camera Y points down.
[[nodiscard]] std::optional<geo::Cuboid> cuboid(const Row &row);

/// Preserve alpha and the independent image box. Reject roll and pitch.
[[nodiscard]] Row replace(Row row, const geo::Cuboid &solid);

using Matrix = std::array<double, 12>;

struct Calibration {
    File file;
    ResourceKey revision;
    std::array<std::optional<Matrix>, 4> projection = {};
    std::optional<std::array<double, 9>> rectification = {};
    std::optional<Matrix> lidar_camera = {}, imu_lidar = {};
};

/// Parse the selected calibration dialect and pin it to the supplied resource revision.
[[nodiscard]] Calibration calibration(io::Reader input, File file, ResourceKey revision,
                                      const Limits &limits = {});

struct Bound {
    std::size_t row;
    std::uint64_t frame;
    std::optional<geo::Cuboid> solid;
};

/// Resolve a versioned frame or sequence and its requested camera only.
/// Input order, gaps, ignored rows and missing 3D geometry are preserved.
[[nodiscard]] std::vector<Bound> bind(const Labels &labels, const Calibration &calibration,
                                      ResourceKey expected, unsigned camera = 2,
                                      const Limits &limits = {});
enum class Part { labels, calibration };

class Export {
public:
    [[nodiscard]] const Plan &plan() const & noexcept { return plan_; }

    const Plan &plan() const && = delete;

    /// Write the requested label or calibration part after checking the export key.
    [[nodiscard]] std::uint64_t write(const ExportKey &current, Part part, const io::Sink &sink,
                                      std::uint64_t *accepted = nullptr) const;

private:
    friend Export check(Labels, std::optional<Calibration>, ExportKey, std::span<const Finding>,
                        std::span<const Finding>, const Limits &);

    Export(Labels labels, std::optional<Calibration> calibration, Plan plan, Limits limits)
        : data_(std::move(labels)), calibration_(std::move(calibration)), plan_(std::move(plan)),
          limits_(limits) {}

    Labels data_;
    std::optional<Calibration> calibration_;
    Plan plan_;
    Limits limits_;
};

/// A standalone label export may omit calibration. When supplied, its
/// exact resource ID and revision must match the export key.
[[nodiscard]] Export check(Labels labels, std::optional<Calibration> calibration, ExportKey key,
                           std::span<const Finding> findings = {},
                           std::span<const Finding> decisions = {}, const Limits &limits = {});

} // namespace didpix::fmt::kitti
