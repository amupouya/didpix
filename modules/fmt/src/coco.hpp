#pragma once

#include <didpix/fmt/coco.hpp>
#include <system_error>

namespace didpix::fmt::coco::detail {

inline void poll(const Limits &limits) {
    if (limits.stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}

inline void limit(bool exceeded) {
    if (exceeded) {
        throw std::length_error("COCO resource limit");
    }
}

// Prediction files are top-level arrays. Their image and category references resolve against a
// separate catalog.
inline bool results(Task task) {
    return task == Task::boxes || task == Task::masks || task == Task::poses;
}

inline void frame(mask::Shape shape, const Limits &limits) {
    poll(limits);
    if (!shape.width || !shape.height || shape.depth != 1) {
        throw Invalid(Fault::shape, "image");
    }
    limit(mask::cells(shape) > limits.pixels);
}

void scan_table(const Index &index, io::Reader input, Table table, size_t capacity,
                const Receive &receive, const Limits &limits);
Record parse_row(const Index &index, const Row &row, std::string_view bytes, const Limits &limits);
uint64_t emit(const Dataset &dataset, const Limits &limits, const io::Sink &sink,
              uint64_t *accepted);

} // namespace didpix::fmt::coco::detail
