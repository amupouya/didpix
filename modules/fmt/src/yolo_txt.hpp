#pragma once

#include <didpix/fmt/yolo_txt.hpp>
#include <system_error>

namespace didpix::fmt::yolo_txt::detail {

inline void poll(const Limits &limits) {
    if (limits.stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}

inline void limit(bool exceeded) {
    if (exceeded) {
        throw std::length_error("YOLO row limit exceeded");
    }
}

inline bool boxes(Grammar grammar) {
    return grammar.task == Task::detect || grammar.task == Task::pose;
}

// Only pose rows carry joint arity. Check the row-width calculation before using it to validate
// or size a batch.
inline void grammar(Grammar g, const Limits &limits) {
    poll(limits);
    if (g.task < Task::detect || g.task > Task::pose ||
        (g.task == Task::pose ? (!g.joints || (g.dimensions != 2 && g.dimensions != 3))
                              : (g.joints || g.dimensions))) {
        throw std::invalid_argument("Invalid YOLO grammar");
    }
    limit(g.joints > limits.vertices || g.joints > (SIZE_MAX - 5) / 3);
}

} // namespace didpix::fmt::yolo_txt::detail
