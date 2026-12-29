#pragma once

/// @file
/// @brief Directional time matching and batched multi-sensor synchronization.

#include <didpix/scene/sensor.hpp>
#include <stop_token>

namespace didpix::scene {

/// Restrict eligible observations by their temporal relation to the query.
enum class Pick : std::uint8_t { nearest, previous, next };

/// Search within one continuous segment using a tolerance in nanoseconds.
struct Query {
    Id segment;
    Time time;
    std::uint64_t tolerance_ns;
    Pick pick = Pick::nearest;
};

/// Report the selected observation and timing evidence for one sensor.
struct Match {
    Id sensor;
    std::optional<Record> record;

    /// Empty when no candidate exists in the requested direction and take.
    /// An out-of-tolerance candidate has a distance but no accepted record.
    std::optional<std::uint64_t> distance_ns;
};

/// Inclusive tolerance. Ties prefer the earlier time and then smaller ID.
[[nodiscard]] Match match(const Series &stream, Query query);

/// Borrow sorted eligible indices in a half-open time window.
[[nodiscard]] std::span<const std::size_t> window(const Series &stream, Id segment, Time begin,
                                                  Time end);
std::span<const std::size_t> window(const Series &&, Id, Time, Time) = delete;

/// Prepared set of distinct sensors for one scene. Preserve input order
/// and a slot for each missing view. Output layout is [query,sensor].
class Rig {
public:
    explicit Rig(std::vector<Series> sensors);

    [[nodiscard]] std::span<const Series> streams() const & noexcept { return sensors_; }

    std::span<const Series> streams() const && = delete;

    /// Write one slot per sensor for each query in query-major order.
    void sync(std::span<const Query> queries, std::span<Match> out,
              const std::stop_token &stop = {}) const;

private:
    std::vector<Series> sensors_;
};

} // namespace didpix::scene
