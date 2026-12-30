#pragma once

/// @file
/// @brief Account for measured batch stages without fabricating missing intervals.

#include <didpix/predict/run.hpp>
#include <array>

namespace didpix::apps::inference {

using Duration = std::chrono::nanoseconds;
enum class Stage { acquire, queue, prepare, execute, decode, postprocess, render };

struct Timing {
    std::array<std::optional<Duration>, 7> stages = {};
    bool cold = false;
    /// Each interval belongs to one batch and can be recorded only once.
    void record(Stage stage, Duration elapsed);
    [[nodiscard]] std::optional<Duration> at(Stage stage) const;
    /// Sum of observed work only. Overlapping stages are not wall time.
    [[nodiscard]] Duration work() const;
};

[[nodiscard]] Timing timing(const predict::Execution &execution);

} // namespace didpix::apps::inference
