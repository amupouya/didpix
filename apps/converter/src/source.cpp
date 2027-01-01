#include <didpix/apps/converter/source.hpp>

namespace didpix::apps::converter {

Source::Source(io::Reader input, data::Version document, fmt::coco::Limits limits)
    : document_(document), source_(input, {document.id, document.revision},
                                   fmt::coco::Task::instances, nullptr, limits) {}

fmt::coco::Image Source::image(fmt::coco::Id id) const {
    return std::get<fmt::coco::Image>(source_.read(index().image_row(id)));
}

std::span<const size_t> Source::rows(fmt::coco::Id id) const & {
    (void)index().image(id);
    return index().select(id);
}

void Source::scan(fmt::coco::Id id, const fmt::coco::Receive &receive, size_t capacity,
                  std::stop_token stop) const {
    source_.scan(rows(id), capacity, receive, stop);
}

void Source::scan_table(fmt::coco::Table table, const fmt::coco::Receive &receive, size_t capacity,
                        std::stop_token stop) const {
    source_.scan_table(table, capacity, receive, stop);
}

} // namespace didpix::apps::converter
