#include <didpix/apps/review/resume.hpp>
#include <algorithm>

namespace didpix::apps::review {

Cursor cursor(const Queue &q, std::size_t position) {
    if (position > q.items.size()) {
        throw std::out_of_range("Queue position past end");
    }
    Cursor result{q.snapshot, q.config.queue, position, {}};
    if (position < q.items.size()) {
        result.next = q.items[position].sample.ref;
    }
    return result;
}

Cursor advance(const Queue &q, Cursor current, data::Ref completed) {
    if (current != cursor(q, current.position) || current.next != completed) {
        throw std::invalid_argument("Stale review cursor");
    }
    return cursor(q, current.position + 1);
}

Window prefetch(const Queue &q, Cursor current, std::span<const std::optional<size_t>> sizes,
                size_t max_items, size_t max_bytes) {
    if (current != cursor(q, current.position) || sizes.size() != q.items.size()) {
        throw std::invalid_argument("Stale prefetch manifest");
    }
    Window result{current.position, 0, 0, false};
    auto remaining = sizes.subspan(current.position);
    for (auto n : remaining.first(std::min(max_items, remaining.size()))) {
        if (!n || *n > max_bytes - result.bytes) {
            result.blocked = true;
            break;
        }
        result.bytes += *n;
        ++result.count;
    }
    return result;
}

} // namespace didpix::apps::review
