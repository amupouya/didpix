#include "coco.hpp"
#include <algorithm>
#include <cstring>

namespace didpix::fmt::coco {

namespace {

using namespace detail;

/// Sequential selections share a read-ahead buffer. Memory input is
/// borrowed directly. A large row reuses the same scratch on the next call.
struct Window {
    const Index &index;
    io::Reader reader;
    const Limits &limits;
    std::vector<std::byte> buffer = {};
    uint64_t first = 0;

    Window(const Index &idx, io::Reader r, ResourceKey revision, const Limits &bounds)
        : index(idx), reader(r.window({r.tell(), r.remaining()})), limits(bounds) {
        poll(limits);
        if (idx.revision() != revision || reader.size() != idx.bytes()) {
            throw std::invalid_argument("Stale COCO resource");
        }
        if (!limits.chunk) {
            throw std::invalid_argument("Empty input window");
        }
        limit(reader.size() > limits.bytes);
    }

    const Row &row(size_t i) const {
        if (i >= index.rows().size()) {
            throw std::out_of_range("Unknown COCO row");
        }
        return index.rows()[i];
    }

    // A record crossing a chunk boundary keeps the bytes already fetched.
    // Sparse access never pulls in an unrelated chunk.
    void refill(uint64_t offset, size_t count, bool sequential) {
        const auto end = first + buffer.size();
        size_t saved = 0;
        if (sequential && offset >= first && offset < end) {
            saved = size_t(end - offset);
            std::memmove(buffer.data(), buffer.data() + (offset - first), saved);
        }
        first = offset;
        const auto chunk = std::min(limits.chunk, size_t(1u << 20));
        const auto capacity = sequential ? std::max(count, chunk) : count;
        buffer.resize(size_t(std::min<uint64_t>(capacity, reader.size() - first)));
        reader.seek(first + saved);
        reader.exact(std::span(buffer).subspan(saved), limits.stop);
    }

    Record get(size_t i, bool sequential = false) {
        poll(limits);
        auto &r = row(i);
        auto count = r.range.count(limits.record);
        std::span<const std::byte> view;
        if (auto bytes = reader.borrowed()) {
            view = bytes->subspan(size_t(r.range.offset()), count);
        } else {
            if (r.range.offset() < first || r.range.end() > first + buffer.size()) {
                refill(r.range.offset(), count, sequential);
            }
            view = std::span(buffer).subspan(size_t(r.range.offset() - first), count);
        }
        auto item =
            parse_row(index, r, {reinterpret_cast<const char *>(view.data()), view.size()}, limits);
        poll(limits);
        return item;
    }
};

template <class RowAt>
void batches(Window &window, size_t count, RowAt at, size_t capacity, const Receive &receive,
             bool sequential, std::optional<Table> table = {}) {
    auto &limits = window.limits;
    if (!capacity || !receive) {
        throw std::invalid_argument("Missing COCO batch capacity or receiver");
    }
    limit(count > limits.rows);
    std::vector<Item> items;
    items.reserve(std::min({count, capacity, size_t(1024)}));
    size_t bytes = 0;
    auto emit = [&] {
        if (items.empty()) {
            return;
        }
        poll(limits);
        receive(items);
        poll(limits);
        items.clear();
        bytes = 0;
    };
    for (size_t i = 0; i < count; ++i) {
        auto id = at(i);
        const auto &row = window.row(id);
        if (table && row.table != *table) {
            poll(limits);
            continue;
        }
        auto amount = row.range.count(limits.batch);
        if (items.size() == capacity || amount > limits.batch - bytes) {
            emit();
        }
        items.push_back({id, window.get(id, sequential)});
        bytes += amount;
    }
    emit();
}

} // namespace

Record read(const Index &index, io::Reader reader, ResourceKey revision, size_t row,
            const Limits &limits) {
    return Window(index, reader, revision, limits).get(row);
}

void scan(const Index &index, io::Reader input, ResourceKey revision, size_t capacity,
          const Receive &receive, const Limits &limits) {
    Window window(index, input, revision, limits);
    batches(window, index.rows().size(), [](size_t i) { return i; }, capacity, receive, true);
}

void scan(const Index &index, io::Reader input, ResourceKey revision, std::span<const size_t> rows,
          size_t capacity, const Receive &receive, const Limits &limits) {
    Window window(index, input, revision, limits);
    limit(rows.size() > limits.rows);
    for (auto i : rows) {
        poll(limits);
        (void)window.row(i);
    }
    batches(window, rows.size(), [&](size_t i) { return rows[i]; }, capacity, receive, false);
}

void detail::scan_table(const Index &index, io::Reader input, Table table, size_t capacity,
                        const Receive &receive, const Limits &limits) {
    if (table < Table::images || table > Table::metadata) {
        throw std::invalid_argument("Unknown COCO table");
    }
    Window window(index, input, index.revision(), limits);
    batches(
        window, index.rows().size(), [](size_t i) { return i; }, capacity, receive, true, table);
}

mask::Runs unpack(const Rle &r, const rle::Limits &limits) {
    return std::visit([&](auto &counts) { return rle::coco(r.shape, counts, limits); }, r.counts);
}

} // namespace didpix::fmt::coco
