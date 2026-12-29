#include "coco.hpp"
#include <algorithm>
namespace didpix::fmt::coco {
namespace {
using namespace detail;
/// Sequential selections share a read-ahead buffer. Memory input is
/// borrowed directly. A large row reuses the same scratch on the next call.
struct Window {
    const Index &index;
    io::Reader reader;
    const Limits &l;
    std::vector<std::byte> buffer = {};
    uint64_t first = 0;
    Window(const Index &idx, io::Reader r, ResourceKey revision, const Limits &limits)
        : index(idx), reader(r.window({r.tell(), r.remaining()})), l(limits) {
        poll(l);
        if (idx.revision() != revision || reader.size() != idx.bytes()) {
            throw std::invalid_argument("Stale COCO resource");
        }
        if (!l.chunk) {
            throw std::invalid_argument("Empty input window");
        }
        limit(reader.size() > l.bytes);
    }
    const Row &row(size_t i) const {
        if (i >= index.rows().size()) {
            throw std::out_of_range("Unknown COCO row");
        }
        return index.rows()[i];
    }
    Record get(size_t i) {
        poll(l);
        auto &r = row(i);
        auto n = r.range.count(l.record);
        std::span<const std::byte> view;
        if (auto bytes = reader.borrowed()) {
            view = bytes->subspan(size_t(r.range.offset()), n);
        } else {
            if (r.range.offset() < first || r.range.end() > first + buffer.size()) {
                first = r.range.offset();
                auto chunk = std::min(l.chunk, size_t(1u << 20));
                auto capacity = std::max(n, chunk);
                buffer.resize(size_t(std::min<uint64_t>(capacity, reader.size() - first)));
                reader.seek(first);
                reader.exact(buffer, l.stop);
            }
            view = std::span(buffer).subspan(size_t(r.range.offset() - first), n);
        }
        auto item =
            parse_row(index, r, {reinterpret_cast<const char *>(view.data()), view.size()}, l);
        poll(l);
        return item;
    }
};
template <class RowAt>
void batches(Window &w, size_t n, RowAt at, size_t capacity, const Receive &receive) {
    auto &l = w.l;
    if (!capacity || !receive) {
        throw std::invalid_argument("Missing COCO batch capacity or receiver");
    }
    limit(n > l.rows);
    std::vector<Item> items;
    items.reserve(std::min({n, capacity, size_t(1024)}));
    size_t bytes = 0;
    auto emit = [&] {
        if (items.empty()) {
            return;
        }
        poll(l);
        receive(items);
        poll(l);
        items.clear();
        bytes = 0;
    };
    for (size_t i = 0; i < n; ++i) {
        auto id = at(i);
        auto amount = w.row(id).range.count(l.batch);
        if (items.size() == capacity || amount > l.batch - bytes) {
            emit();
        }
        items.push_back({id, w.get(id)});
        bytes += amount;
    }
    emit();
}
} // namespace
Record read(const Index &index, io::Reader r, ResourceKey k, size_t row, const Limits &l) {
    return Window(index, r, k, l).get(row);
}
void scan(const Index &index, io::Reader input, ResourceKey k, size_t capacity,
          const Receive &receive, const Limits &l) {
    Window w(index, input, k, l);
    batches(w, index.rows().size(), [](size_t i) { return i; }, capacity, receive);
}
void scan(const Index &index, io::Reader input, ResourceKey k, std::span<const size_t> rows,
          size_t capacity, const Receive &receive, const Limits &l) {
    Window w(index, input, k, l);
    limit(rows.size() > l.rows);
    for (auto i : rows) {
        poll(l);
        (void)w.row(i);
    }
    batches(w, rows.size(), [&](size_t i) { return rows[i]; }, capacity, receive);
}
mask::Runs unpack(const Rle &r, const rle::Limits &l) {
    return std::visit([&](auto &counts) { return rle::coco(r.shape, counts, l); }, r.counts);
}
} // namespace didpix::fmt::coco
