#include "record_codec.hpp"
#include <algorithm>
#include <cstring>

namespace didpix::fmt::record {

Corrupt::Corrupt(Fault f, uint64_t pos)
    : std::runtime_error("Corrupt TFRecord shard"), fault(f), offset(pos) {}

namespace {

using namespace detail;

template <class T>
T load(const std::byte *bytes) {
    T value = 0;
    for (size_t i = 0; i < sizeof(T); ++i) {
        value |= T(std::to_integer<uint8_t>(bytes[i])) << (8 * i);
    }
    return value;
}

/// Read just enough inflated bytes for the current field. Even a header can
/// cross a compressed member boundary. Only complete members permit EOF.
class Source {
    io::Reader reader;
    Compression codec;
    const Limits &limits;
    z_stream z{};
    Block block;
    bool ended = false;

    size_t pull(std::span<std::byte> out) {
        poll(limits);
        if (codec == Compression::none) {
            return reader.read(out, limits.stop);
        }
        z.next_out = reinterpret_cast<Bytef *>(out.data());
        z.avail_out = static_cast<uInt>(out.size());
        while (z.avail_out) {
            poll(limits);
            if (ended) {
                if (!z.avail_in && !reader.remaining()) {
                    break;
                }
                if (codec != Compression::gzip || inflateReset(&z) != Z_OK) {
                    throw Corrupt(Fault::compression, pos);
                }
                ended = false;
            }
            if (!z.avail_in) {
                z.avail_in = static_cast<uInt>(reader.read(block, limits.stop));
                z.next_in = reinterpret_cast<Bytef *>(block.data());
            }
            auto status = inflate(&z, Z_NO_FLUSH);
            if (status == Z_STREAM_END) {
                ended = true;
            } else if (status != Z_OK) {
                throw Corrupt(Fault::compression, pos);
            }
        }
        return out.size() - z.avail_out;
    }

public:
    uint64_t pos = 0;

    Source(io::Reader input, Compression c, const Limits &bounds)
        : reader(input), codec(c), limits(bounds) {
        limit(reader.remaining() > bounds.encoded);
        if (codec != Compression::none && inflateInit2(&z, window(codec)) != Z_OK) {
            throw std::runtime_error("Cannot initialize decompression");
        }
    }

    ~Source() {
        if (codec != Compression::none) {
            inflateEnd(&z);
        }
    }

    Source(const Source &) = delete;

    bool exact(std::span<std::byte> out, Fault fault) {
        auto n = pull(out);
        if (!n && fault == Fault::header) {
            return false;
        }
        if (n != out.size()) {
            throw Corrupt(fault, pos + n);
        }
        limit(n > limits.inflated - pos);
        pos += n;
        return true;
    }

    std::optional<Bytes> borrow(uint64_t n) {
        if (codec != Compression::none) {
            return {};
        }
        if (n > reader.remaining()) {
            throw Corrupt(Fault::data, pos);
        }
        if (auto memory = reader.borrowed()) {
            auto result = memory->first(static_cast<size_t>(n));
            reader.seek(reader.tell() + n);
            pos += n;
            return result;
        }
        return {};
    }
};

Summary process(io::Reader input, Compression codec, const Receive &receive, const Limits &limits,
                std::vector<io::Range> *index) {
    Source source(input, codec, limits);
    Summary totals{0, input.remaining(), 0};
    Block scratch;
    std::vector<std::byte> payload;
    std::array<std::byte, 12> h;
    while (source.exact(h, Fault::header)) {
        auto start = source.pos - h.size();
        limit(totals.records >= limits.records);
        if (masked(extend(0, Bytes(h).first(8))) != load<uint32_t>(h.data() + 8)) {
            throw Corrupt(Fault::length_crc, start);
        }
        auto n = load<uint64_t>(h.data());
        limit(n > limits.payload || n > limits.inflated - source.pos ||
              limits.inflated - source.pos - n < 4);
        Frame frame{totals.records, start, n, {}};
        if (codec == Compression::none) {
            frame.payload.emplace(source.pos, n);
        }
        auto borrowed = source.borrow(n);
        if (!borrowed && receive) {
            limit(n > payload.max_size());
            payload.resize(static_cast<size_t>(n));
        }
        uint32_t crc = 0;
        for (uint64_t i = 0; i < n;) {
            poll(limits);
            auto size = static_cast<size_t>(std::min<uint64_t>(scratch.size(), n - i));
            if (borrowed) {
                crc = extend(crc, borrowed->subspan(static_cast<size_t>(i), size));
            } else {
                auto chunk = receive ? std::span(payload).subspan(static_cast<size_t>(i), size)
                                     : std::span(scratch).first(size);
                source.exact(chunk, Fault::data);
                crc = extend(crc, chunk);
            }
            i += size;
        }
        std::array<std::byte, 4> end;
        source.exact(end, Fault::trailer);
        if (masked(crc) != load<uint32_t>(end.data())) {
            throw Corrupt(Fault::payload_crc, source.pos - 4);
        }
        if (index) {
            limit(index->size() >= limits.index_bytes / sizeof(io::Range));
            index->push_back(*frame.payload);
        }
        if (receive) {
            receive(frame, borrowed.value_or(Bytes(payload)));
        }
        ++totals.records;
    }
    totals.inflated = source.pos;
    return totals;
}

} // namespace

Summary scan(io::Reader reader, Compression c, const Receive &visitor, const Limits &limits) {
    return process(reader, c, visitor, limits, nullptr);
}

Index::Index(io::Reader r, const Limits &limits) : input_(r.window({r.tell(), r.remaining()})) {
    process(input_, Compression::none, {}, limits, &ranges_);
}

io::Reader Index::read(size_t i) const {
    return input_.window(range(i));
}

io::Range Index::range(size_t i) const {
    return ranges_.at(i);
}

} // namespace didpix::fmt::record
