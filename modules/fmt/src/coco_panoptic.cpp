#include "coco.hpp"
#include <algorithm>
#include <queue>
#include <unordered_map>

namespace didpix::fmt::coco {

namespace {

using namespace detail;
using Lookup = std::unordered_map<Id, size_t>;

Lookup index_segments(mask::Shape shape, std::span<const Segment> segments, const Limits &limits) {
    frame(shape, limits);
    limit(segments.size() > limits.segments || shape.width > SIZE_MAX / 3);
    Lookup result;
    result.reserve(segments.size());
    for (size_t i = 0; i < segments.size(); ++i) {
        poll(limits);
        auto id = segments[i].id;
        if (!id || id > 0xffffff) {
            throw Invalid(Fault::range, "segment.id", {}, 0, id);
        }
        if (!result.emplace(id, i).second) {
            throw Invalid(Fault::duplicate, "segment.id", {}, 0, id);
        }
    }
    return result;
}

void check(const Segment &segment, const mask::Runs &cells, const Limits &limits) {
    auto measurement = mask::measure(cells, limits.stop);
    if (!measurement.bounds) {
        throw Invalid(Fault::empty_segment, "segment", {}, 0, segment.id);
    }
    if (measurement.count != segment.area) {
        throw Invalid(Fault::area, "segment.area", {}, 0, segment.id);
    }
    auto [first, end] = *measurement.bounds;
    geo::XYWH actual{double(first.x), double(first.y), double(end.x - first.x),
                     double(end.y - first.y)};
    if (segment.box != actual) {
        throw Invalid(Fault::bounds, "segment.bbox", {}, 0, segment.id);
    }
}

/// Merge canonical scanlines in O(runs log segments) with one cursor per
/// nonempty mask. A validation pass precedes the first output callback.
template <class Emit>
void merge(std::span<const mask::Runs> masks, const Limits &limits, Emit emit) {
    struct Cursor {
        size_t mask, at;
    };

    auto current_run = [&](Cursor c) { return masks[c.mask].spans()[c.at]; };
    auto after = [&](Cursor a, Cursor b) {
        auto x = current_run(a), y = current_run(b);
        return std::tie(x.y, x.x0) > std::tie(y.y, y.x0);
    };
    std::priority_queue<Cursor, std::vector<Cursor>, decltype(after)> heap(after);
    for (size_t i = 0; i < masks.size(); ++i) {
        if (!masks[i].spans().empty()) {
            heap.push({i, 0});
        }
    }
    mask::Run previous{};
    while (!heap.empty()) {
        poll(limits);
        auto cursor = heap.top();
        heap.pop();
        const auto span = current_run(cursor);
        if (previous.y == span.y && previous.x1 > span.x0) {
            throw Invalid(Fault::overlap, "segments_info");
        }
        emit(cursor.mask, span);
        previous = span;
        if (++cursor.at < masks[cursor.mask].spans().size()) {
            heap.push(cursor);
        }
    }
}

} // namespace

std::vector<mask::Runs> decode(mask::Shape shape, std::span<const Segment> segments,
                               const ReadRGB &read, const Limits &limits) {
    if (!read) {
        throw std::invalid_argument("Missing RGB source");
    }
    auto lookup = index_segments(shape, segments, limits);
    std::vector<std::vector<mask::Run>> runs(segments.size());
    size_t run_count = 0;
    limit(size_t(shape.width) * 3 > limits.record);
    std::vector<uint8_t> row(size_t(shape.width) * 3);
    // COCO stores the least significant byte in red. Zero denotes void.
    auto segment_id = [&](size_t x) {
        auto i = x * 3;
        return Id(row[i]) | (Id(row[i + 1]) << 8) | (Id(row[i + 2]) << 16);
    };
    for (uint32_t y = 0; y < shape.height; ++y) {
        poll(limits);
        read(y, row);
        for (uint32_t x = 0; x < shape.width;) {
            auto start = x;
            Id id = segment_id(x++);
            while (x < shape.width && segment_id(x) == id) {
                if (!(x % 4096)) {
                    poll(limits);
                }
                ++x;
            }
            if (!(start % 4096)) {
                poll(limits);
            }
            if (!id) {
                continue;
            }
            auto slot = lookup.find(id);
            if (slot == lookup.end()) {
                throw Invalid(Fault::unknown_segment, "rgb", {},
                              (uint64_t(y) * shape.width + start) * 3, id);
            }
            limit(run_count >= limits.runs);
            ++run_count;
            runs[slot->second].push_back({0, y, start, x});
        }
    }
    std::vector<mask::Runs> decoded;
    decoded.reserve(segments.size());
    for (size_t i = 0; i < segments.size(); ++i) {
        poll(limits);
        decoded.emplace_back(shape, std::move(runs[i]));
        check(segments[i], decoded.back(), limits);
    }
    poll(limits);
    return decoded;
}

void verify(mask::Shape shape, std::span<const Segment> segments, std::span<const mask::Runs> masks,
            const Limits &limits) {
    (void)index_segments(shape, segments, limits);
    if (masks.size() != segments.size()) {
        throw Invalid(Fault::missing, "segment masks");
    }
    size_t remaining = limits.runs;
    for (size_t i = 0; i < masks.size(); ++i) {
        poll(limits);
        const auto &cells = masks[i];
        if (cells.shape() != shape) {
            throw Invalid(Fault::shape, "segment mask", {}, 0, segments[i].id);
        }
        limit(cells.spans().size() > remaining);
        remaining -= cells.spans().size();
        check(segments[i], cells, limits);
    }
    merge(masks, limits, [](size_t, mask::Run) {});
}

void encode(mask::Shape shape, std::span<const Segment> segments, std::span<const mask::Runs> masks,
            const WriteRGB &write, const Limits &limits) {
    if (!write) {
        throw std::invalid_argument("Missing RGB destination");
    }
    verify(shape, segments, masks, limits);
    limit(size_t(shape.width) * 3 > limits.record);
    std::vector<uint8_t> row(size_t(shape.width) * 3);
    uint32_t y = 0;
    auto flush = [&] {
        poll(limits);
        write(y++, row);
        std::ranges::fill(row, 0);
    };
    merge(masks, limits, [&](size_t i, mask::Run r) {
        while (y < r.y) {
            flush();
        }
        auto id = segments[i].id;
        for (size_t x = r.x0; x < r.x1; ++x) {
            if (!(x % 4096)) {
                poll(limits);
            }
            row[3 * x] = uint8_t(id);
            row[3 * x + 1] = uint8_t(id >> 8);
            row[3 * x + 2] = uint8_t(id >> 16);
        }
    });
    while (y < shape.height) {
        flush();
    }
    poll(limits);
}

} // namespace didpix::fmt::coco
