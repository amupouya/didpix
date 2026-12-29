#pragma once

#include <didpix/fmt/cvat.hpp>
#include <map>
#include <set>
#include <system_error>

namespace didpix::fmt::cvat::detail {

using View = std::string_view;
inline constexpr std::array<View, 8> kinds = {"box",      "polygon", "polyline", "points",
                                              "skeleton", "mask",    "tag",      "ellipse"};

inline void poll(const Limits &limits) {
    if (limits.stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}

inline void limit(bool exceeded) {
    if (exceeded) {
        throw std::length_error("CVAT resource limit");
    }
}

inline void frame(mask::Shape extent) {
    if (!extent.width || !extent.height || extent.depth != 1) {
        throw Invalid("size");
    }
}

// Keep record IDs and cumulative limits across callbacks so a later batch cannot reuse an
// earlier ID.
struct Validator {
    Report &report;
    const Limits &limits;
    std::set<Id> ids = {};
    std::set<std::pair<View, View>> fixed = {};
    size_t attributes = 0;
    Validator(Report &out, const Limits &limits);
    void record(const Record &record);
    void track(const Track &t);
    void shape(const Shape &s, mask::Shape extent, bool track, bool element = false);
    void fields(const Fields &values, std::initializer_list<View> reserved = {});
};

uint64_t emit(const Document &d, const Limits &limits, const io::Sink &sink, uint64_t *accepted);

} // namespace didpix::fmt::cvat::detail
