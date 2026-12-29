#include "voc.hpp"
#include <algorithm>
#include <queue>
#include <map>

namespace didpix::fmt::voc {

namespace {

using namespace detail;

void plane(Plane p) {
    if (p != Plane::classes && p != Plane::objects) {
        throw std::invalid_argument("Unknown VOC plane");
    }
}

uint32_t color(RGB c) {
    return (uint32_t(c[0]) << 16) | (uint32_t(c[1]) << 8) | c[2];
}

struct Cursor {
    uint8_t index;
    std::span<const mask::Run> runs;

    bool operator<(const Cursor &other) const {
        auto &a = runs.front();
        auto &b = other.runs.front();
        return std::tie(a.y, a.x0) > std::tie(b.y, b.x0);
    }
};

/// Traverse all active layers together. Scratch is bounded by the palette
/// width, even when individual runs span a very large image.
class Scan {
public:
    Scan(const Indexed &map, const Limits &bounds) : limits(bounds) {
        poll(limits);
        frame(map.shape);
        plane(map.plane);
        size_t remaining = limits.runs;
        std::array<bool, 256> present{};
        for (auto &layer : map.layers) {
            auto code = layer.index;
            if (!code || present[code] || layer.cells.shape() != map.shape ||
                layer.cells.spans().empty()) {
                throw Invalid("palette layer");
            }
            present[code] = true;
            auto runs = layer.cells.spans();
            limit(runs.size() > remaining);
            remaining -= runs.size();
            heap.push({code, runs});
        }
    }

    bool next() {
        poll(limits);
        if (heap.empty()) {
            return false;
        }
        auto cursor = heap.top();
        heap.pop();
        auto r = cursor.runs.front();
        if (r.y == span.y && r.x0 < span.x1) {
            throw Invalid("overlapping palette layers");
        }
        span = r;
        code = cursor.index;
        cursor.runs = cursor.runs.subspan(1);
        if (!cursor.runs.empty()) {
            heap.push(cursor);
        }
        return true;
    }

    mask::Run span{};
    uint8_t code = 0;

private:
    const Limits &limits;
    std::priority_queue<Cursor> heap;
};

} // namespace

std::array<RGB, 256> palette() {
    std::array<RGB, 256> colors{};
    for (unsigned i = 0; i < 256; ++i) {
        auto bits = i;
        for (unsigned shift = 0; shift < 8; ++shift) {
            for (unsigned channel = 0; channel < 3; ++channel) {
                colors[i][channel] |= uint8_t(((bits >> channel) & 1u) << (7 - shift));
            }
            bits >>= 3;
        }
    }
    return colors;
}

std::vector<uint8_t> indices(std::span<const RGB> rgb, std::span<const RGB> colors,
                             const Limits &limits) {
    poll(limits);
    limit(rgb.size() > limits.bytes);
    if (colors.empty() || colors.size() > 256) {
        throw Invalid("palette size");
    }
    std::map<uint32_t, uint8_t> lookup;
    for (size_t i = 0; i < colors.size(); ++i) {
        if (!lookup.emplace(color(colors[i]), uint8_t(i)).second) {
            throw Invalid("ambiguous palette");
        }
    }
    std::vector<uint8_t> out;
    out.reserve(rgb.size());
    for (size_t i = 0; i < rgb.size(); ++i) {
        if (!(i % 4096)) {
            poll(limits);
        }
        auto it = lookup.find(color(rgb[i]));
        if (it == lookup.end()) {
            throw Invalid("unknown color", 0, i * 3);
        }
        out.push_back(it->second);
    }
    return out;
}

Indexed decode(Plane p, mask::Shape shape, std::span<const uint8_t> pixels, const Limits &limits) {
    poll(limits);
    frame(shape);
    plane(p);
    if (mask::cells(shape) != pixels.size()) {
        throw Invalid("indexed plane extent");
    }
    limit(pixels.size() > limits.bytes);
    std::array<std::vector<mask::Run>, 256> layers;
    size_t count = 0;
    for (uint32_t y = 0; y < shape.height; ++y) {
        poll(limits);
        auto row = pixels.subspan(size_t(y) * shape.width, shape.width);
        for (uint32_t x = 0; x < shape.width;) {
            auto x0 = x;
            auto code = row[x];
            do {
                if (!(x % 4096)) {
                    poll(limits);
                }
                ++x;
            } while (x < shape.width && row[x] == code);
            if (code) {
                limit(count >= limits.runs);
                ++count;
                layers[code].push_back({0, y, x0, x});
            }
        }
    }
    Indexed out{p, shape, {}};
    for (size_t i = 1; i < layers.size(); ++i) {
        if (!layers[i].empty()) {
            out.layers.push_back({uint8_t(i), mask::Runs(shape, std::move(layers[i]))});
        }
    }
    return out;
}

std::vector<uint8_t> encode(const Indexed &map, const Limits &limits) {
    Scan scan(map, limits);
    auto n = mask::cells(map.shape);
    limit(n > limits.bytes);
    std::vector<uint8_t> out(size_t(n), 0);
    while (scan.next()) {
        auto r = scan.span;
        auto at = size_t(r.y) * map.shape.width;
        std::fill(out.begin() + at + r.x0, out.begin() + at + r.x1, scan.code);
    }
    return out;
}

std::vector<Instance> associate(const Indexed &classes, const Indexed &objects,
                                const Classes &labels, const Limits &limits) {
    if (classes.plane != Plane::classes || objects.plane != Plane::objects ||
        classes.shape != objects.shape) {
        throw Invalid("incompatible planes");
    }
    Scan c(classes, limits), o(objects, limits);
    std::array<std::optional<ann::ClassId>, 256> ids{}, assigned{};
    for (auto &row : classes.layers) {
        if (row.index == 255) {
            continue;
        }
        ids[row.index] = labels.decode(row.index);
        if (!ids[row.index]) {
            throw Invalid("unknown class index");
        }
    }
    bool valid = c.next();
    std::array<bool, 256> observed{};
    while (o.next()) {
        if (o.code == 255) {
            continue;
        }
        observed[o.code] = true;
        auto x = o.span.x0;
        while (x < o.span.x1) {
            while (valid && (c.span.y < o.span.y || (c.span.y == o.span.y && c.span.x1 <= x))) {
                valid = c.next();
            }
            if (!valid || c.span.y != o.span.y || c.span.x0 > x) {
                throw Invalid("instance over background");
            }
            if (c.code != 255) {
                auto &label = assigned[o.code];
                if (label && label != ids[c.code]) {
                    throw Invalid("inconsistent instance class");
                }
                label = ids[c.code];
            }
            x = std::min(c.span.x1, o.span.x1);
        }
    }
    while (valid) {
        valid = c.next();
    }
    std::vector<Instance> result;
    for (size_t i = 1; i < 255; ++i) {
        if (observed[i] && !assigned[i]) {
            throw Invalid("unresolved instance class");
        }
        if (assigned[i]) {
            result.push_back({uint8_t(i), *assigned[i]});
        }
    }
    return result;
}

} // namespace didpix::fmt::voc
