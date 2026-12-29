#pragma once

/// @file
/// @brief Sensor descriptors and searchable time series with stable source identities.

#include <didpix/scene/clock.hpp>
#include <didpix/geo/frames.hpp>
#include <optional>
#include <vector>

namespace didpix::scene {

using Id = std::uint64_t;

/// Group sensor records by acquisition modality.
enum class Kind : std::uint8_t { camera, lidar, depth, pose, radar, imu, other };

struct Sensor {
    Id scene, id;
    Kind kind;
    geo::Frame frame;
    Clock clock = {};
    bool operator==(const Sensor &) const = default;
};

/// A source key is independent of sorted positions and sensor clock rounding.
struct Source {
    Id scene, sensor, sample;
    bool operator==(const Source &) const = default;
};

/// A raw observation retains its clock tick even when the payload is unavailable.
struct Sample {
    Id id;
    std::int64_t tick;
    Id segment = 0;
    bool available = true;
    std::optional<Id> calibration = {};
};

/// Pair normalized scene time with the original input row.
struct Record {
    Sample sample;
    Time time;
    std::size_t row;
};

/// Reject invalid frames and sensor kinds. Sensor identifiers are scene-local.
void validate(const Sensor &sensor);

/// Own a time index, preserving original input rows, missing records and
/// raw ticks. A segment identifies one continuous take. Sample IDs must be
/// unique within a sensor. Available entries are unique per normalized
/// instant and segment, with the smallest available sample ID winning.
class Series {
public:
    /// Build the lookup indexes without retaining the caller's sample span.
    Series(Sensor sensor, std::span<const Sample> samples);

    [[nodiscard]] Sensor sensor() const noexcept { return sensor_; }

    [[nodiscard]] std::span<const Record> records() const & noexcept { return records_; }

    std::span<const Record> records() const && = delete;

    /// Sorted record indices for one segment, excluding missing samples.
    [[nodiscard]] std::span<const std::size_t> eligible(Id segment) const &;
    std::span<const std::size_t> eligible(Id) const && = delete;

    /// Recover the full record, including unavailable observations.
    [[nodiscard]] std::optional<Record> find(Id sample) const;

private:
    Sensor sensor_;
    std::vector<Record> records_;
    std::vector<std::size_t> ids_, valid_;
};

} // namespace didpix::scene
