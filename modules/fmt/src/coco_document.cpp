#include "coco.hpp"

namespace didpix::fmt::coco {
namespace {

std::shared_ptr<const std::vector<std::byte>> retain(io::Reader input, const Limits &limits,
                                                     size_t budget) {
    detail::poll(limits);
    detail::limit(input.remaining() > limits.bytes);
    if (!budget || input.borrowed() || input.remaining() > budget) {
        return {};
    }
    return std::make_shared<const std::vector<std::byte>>(
        input.take(input.remaining(), budget, limits.stop));
}

template <class Operation>
void with_stop(const Limits &limits, std::stop_token stop, const Operation &run) {
    if (!stop.stop_possible() || stop == limits.stop) {
        return run(limits);
    }
    std::stop_source combined;
    auto cancel = [&] { combined.request_stop(); };
    std::stop_callback original(limits.stop, cancel), request(stop, cancel);
    auto effective = limits;
    effective.stop = combined.get_token();
    run(effective);
}

} // namespace

Document::Document(io::Reader input, ResourceKey revision, Task task, const Catalog *external,
                   Limits limits, size_t resident_bytes)
    : limits_(limits), storage_(retain(input, limits, resident_bytes)),
      reader_(storage_ ? io::Reader(*storage_) : input),
      index_(reader_, revision, task, external, limits_) {}

Record Document::read(size_t row) const {
    return coco::read(index_, reader_, index_.revision(), row, limits_);
}

void Document::scan(std::span<const size_t> rows, size_t capacity, const Receive &receive,
                    std::stop_token stop) const {
    with_stop(limits_, stop, [&](const Limits &limits) {
        coco::scan(index_, reader_, index_.revision(), rows, capacity, receive, limits);
    });
}

void Document::scan_table(Table table, size_t capacity, const Receive &receive,
                          std::stop_token stop) const {
    with_stop(limits_, stop, [&](const Limits &limits) {
        detail::scan_table(index_, reader_, table, capacity, receive, limits);
    });
}

} // namespace didpix::fmt::coco
