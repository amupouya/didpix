#include <didpix/mask/regions.hpp>
#include <didpix/buf/access.hpp>
#include <algorithm>
#include <vector>
#include <tuple>

namespace didpix::mask {

namespace {

// One ordered stream per nonempty tile. All comparisons use global
// coordinates so different tile heights and slice boundaries need no padding.
struct Stream {
    std::span<const Run> remaining;
    Cell base;
    Run head{};

    bool advance(Window w, const std::stop_token &stop) {
        while (!remaining.empty()) {
            if ((remaining.size() & 4095u) == 0) {
                checkpoint(stop);
            }
            auto r = remaining.front();
            remaining = remaining.subspan(1);
            const auto z = r.z + base.z, y = r.y + base.y;
            if (z >= w.end.z) {
                return false;
            }
            if (y < w.begin.y || y >= w.end.y) {
                continue;
            }
            const auto x0 = std::max(w.begin.x, r.x0 + base.x),
                       x1 = std::min(w.end.x, r.x1 + base.x);
            if (x0 < x1) {
                head = {z, y, x0, x1};
                return true;
            }
        }
        return false;
    }

    bool operator<(const Stream &b) const {
        return std::tie(head.z, head.y, head.x0) > std::tie(b.head.z, b.head.y, b.head.x0);
    }
};

struct Crop {
    Cell base;
    Builder builder;

    void operator()(Run r) {
        builder.append({r.z - base.z, r.y - base.y, r.x0 - base.x, r.x1 - base.x});
    }
};

struct Batch {
    std::span<Run> scratch;
    const ChunkSink &sink;
    const std::stop_token &stop;
    std::size_t used = 0;

    Batch(std::span<Run> s, const ChunkSink &fn, const std::stop_token &token)
        : scratch(s), sink(fn), stop(token) {
        if (s.empty() || !fn) {
            throw std::invalid_argument("Empty span buffer or sink");
        }
    }

    void flush() {
        checkpoint(stop);
        if (used) {
            sink(scratch.first(used));
        }
        checkpoint(stop);
        used = 0;
    }

    void operator()(Run r) {
        scratch[used++] = r;
        if (used == scratch.size()) {
            flush();
        }
    }
};

// A single tile row in a 2D mask owns an exclusive Y band. Its streams
// arrive in X order. When all heads share a Y, consume that row in order
// without heap updates. Sparse, uneven heads use the general merge.
template <class Emit>
void merge(std::span<Stream> streams, Window w, bool planar, Emit emit,
           const std::stop_token &stop) {
    while (planar && !streams.empty()) {
        const auto y = streams.front().head.y;
        if (!std::ranges::all_of(streams, [y](const Stream &s) { return s.head.y == y; })) {
            break;
        }
        std::size_t active = 0;
        for (auto &stream : streams) {
            checkpoint(stop);
            do {
                emit(stream.head);
            } while (stream.advance(w, stop) && stream.head.y == y);
            if (stream.head.y != y) {
                streams[active++] = stream;
            }
        }
        streams = streams.first(active);
    }
    std::make_heap(streams.begin(), streams.end());
    while (!streams.empty()) {
        checkpoint(stop);
        std::pop_heap(streams.begin(), streams.end());
        auto &stream = streams.back();
        emit(stream.head);
        if (stream.advance(w, stop)) {
            std::push_heap(streams.begin(), streams.end());
        } else {
            streams = streams.first(streams.size() - 1);
        }
    }
}

} // namespace

void scan(const Tiles &source, Window w, std::size_t max_tiles,
          const std::function<void(Run)> &emit, const std::stop_token &stop) {
    if (!emit) {
        throw std::invalid_argument("Missing span sink");
    }
    std::vector<Stream> sources;
    source.visit(
        w,
        [&](Cell index, const Runs &data) {
            auto base = source.bounds(index).begin;
            const Cell start{std::max(w.begin.x, base.x) - base.x,
                             std::max(w.begin.y, base.y) - base.y,
                             std::max(w.begin.z, base.z) - base.z};
            Stream stream{data.spans().subspan(data.lower(start)), base};
            if (stream.advance(w, stop)) {
                if (sources.size() >= max_tiles) {
                    throw std::length_error("Too many active mask tiles");
                }
                sources.push_back(stream);
            }
        },
        stop);
    Run pending{};
    auto append = [&](Run r) {
        if (pending.z == r.z && pending.y == r.y && pending.x1 == r.x0) {
            pending.x1 = r.x1;
        } else {
            if (pending.x0 < pending.x1) {
                emit(pending);
            }
            pending = r;
        }
    };
    const bool planar = source.shape().depth == 1;
    auto remaining = std::span(sources);
    while (!remaining.empty()) {
        std::size_t n = remaining.size();
        if (planar) {
            n = 1;
            while (n < remaining.size() && remaining[n].base.y == remaining.front().base.y) {
                ++n;
            }
        }
        merge(remaining.first(n), w, planar, append, stop);
        remaining = remaining.subspan(n);
    }
    if (pending.x0 < pending.x1) {
        emit(pending);
    }
    checkpoint(stop);
}

Runs extract(const Dense &input, Window w, std::size_t limit, const std::stop_token &stop) {
    Crop crop{w.begin, Builder(extent(shape(input), w), limit)};
    scan(input, w, crop, stop);
    checkpoint(stop);
    return std::move(crop.builder).finish();
}

Runs extract(const Runs &input, Window w, std::size_t limit, const std::stop_token &stop) {
    Crop crop{w.begin, Builder(extent(input.shape(), w), limit)};
    scan(input, w, crop, stop);
    return std::move(crop.builder).finish();
}

Runs extract(const Tiles &input, Window w, TileBudget limit, const std::stop_token &stop) {
    Crop crop{w.begin, Builder(extent(input.shape(), w), limit.runs)};
    scan(input, w, limit.tiles, std::ref(crop), stop);
    return std::move(crop.builder).finish();
}

void read(const Tiles &input, Window w, const Writable &output, std::size_t max_tiles,
          const std::stop_token &stop) {
    const auto s = extent(input.shape(), w);
    if (shape(output) != s) {
        throw std::invalid_argument("Window output shape mismatch");
    }
    // Clear logical bytes using the sparse decoder. Padding stays unchanged.
    decode(Runs(s), output, stop);
    scan(
        input, w, max_tiles,
        [&](Run r) {
            auto p = &output.at({r.z - w.begin.z, r.y - w.begin.y, r.x0 - w.begin.x});
            for (auto x = r.x0; x < r.x1; ++x) {
                if ((x & 65535u) == 0) {
                    checkpoint(stop);
                }
                *p = 1;
                if (x + 1 < r.x1) {
                    p += output.strides()[2];
                }
            }
        },
        stop);
}

void chunks(const Dense &input, Window w, std::span<Run> s, const ChunkSink &f,
            const std::stop_token &stop) {
    buf::disjoint(input.footprint(), s);
    Batch batch(s, f, stop);
    scan(input, w, batch, stop);
    batch.flush();
    checkpoint(stop);
}

void chunks(const Runs &input, Window w, std::span<Run> s, const ChunkSink &f,
            const std::stop_token &stop) {
    buf::disjoint(input.spans(), s);
    Batch batch(s, f, stop);
    scan(input, w, batch, stop);
    batch.flush();
    checkpoint(stop);
}

void chunks(const Tiles &input, Window w, std::size_t max_tiles, std::span<Run> s,
            const ChunkSink &f, const std::stop_token &stop) {
    Batch batch(s, f, stop);
    scan(input, w, max_tiles, std::ref(batch), stop);
    batch.flush();
    checkpoint(stop);
}

} // namespace didpix::mask
