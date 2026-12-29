#include <didpix/apps/converter/source.hpp>
#include <algorithm>

namespace didpix::apps::converter {

Source::Source(io::Reader input, data::Version document, fmt::coco::Limits limits)
    : input_(input), document_(document), limits_(limits),
      index_(input, {document.id, document.revision}, fmt::coco::Task::instances, nullptr, limits) {
    // The provider indexes dimensions and annotation ranges by image ID.
    // Keep only the missing lookup for the original filename and attributes.
    const auto count = index_.catalog().images.size();
    if (count > limits.index / sizeof(images_.front())) {
        throw std::length_error("Image table limit");
    }
    images_.reserve(count);
    auto table = index_.rows();
    for (size_t i = 0; i < table.size(); ++i) {
        if (limits.stop.stop_requested()) {
            throw data::Cancelled();
        }
        if (table[i].table == fmt::coco::Table::images) {
            images_.emplace_back(*table[i].id, i);
        }
    }
    std::ranges::sort(images_);
}

fmt::coco::Image Source::image(fmt::coco::Id id) const {
    auto entry = std::ranges::lower_bound(images_, id, {}, [](auto &row) { return row.first; });
    if (entry == images_.end() || entry->first != id) {
        throw std::out_of_range("Unknown image");
    }
    return std::get<fmt::coco::Image>(
        fmt::coco::read(index_, input_, index_.revision(), entry->second, limits_));
}

std::span<const size_t> Source::rows(fmt::coco::Id id) const & {
    (void)index_.image(id);
    return index_.select(id);
}

void Source::scan(fmt::coco::Id id, const fmt::coco::Receive &receive, size_t capacity,
                  std::stop_token stop) const {
    auto limits = limits_;
    std::stop_source combined;
    auto cancel = [&] { combined.request_stop(); };
    std::stop_callback original(limits.stop, cancel), request(stop, cancel);
    limits.stop = combined.get_token();
    fmt::coco::scan(index_, input_, index_.revision(), rows(id), capacity, receive, limits);
}
} // namespace didpix::apps::converter
