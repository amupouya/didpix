#include "record_codec.hpp"
#include <algorithm>

namespace didpix::fmt::record {

namespace {

using namespace detail;

template <class T>
std::array<std::byte, sizeof(T)> little(T value) {
    std::array<std::byte, sizeof(T)> out;
    for (auto &c : out) {
        c = std::byte(value & 255);
        value >>= 8;
    }
    return out;
}

} // namespace

struct Writer::State {
    io::Sink sink;
    Compression codec;
    Limits limits;
    Summary summary;
    bool open = true;
    z_stream z{};
    Block buffer;

    State(io::Sink output, Compression c, Limits bounds)
        : sink(std::move(output)), codec(c), limits(bounds) {
        if (!sink) {
            throw std::invalid_argument("Missing TFRecord output");
        }
        poll(limits);
        if (c != Compression::none && deflateInit2(&z, Z_DEFAULT_COMPRESSION, Z_DEFLATED, window(c),
                                                   8, Z_DEFAULT_STRATEGY) != Z_OK) {
            throw std::runtime_error("Cannot initialize compression");
        }
    }

    ~State() {
        if (codec != Compression::none) {
            deflateEnd(&z);
        }
    }

    void send(Bytes chunk) {
        poll(limits);
        if (chunk.empty()) {
            return;
        }
        limit(chunk.size() > limits.encoded - summary.encoded);
        sink(chunk);
        summary.encoded += chunk.size();
    }

    void put(Bytes data, bool last = false) {
        if (codec == Compression::none) {
            send(data);
            return;
        }
        // zlib's input pointer is mutable in older public headers.
        z.next_in = reinterpret_cast<Bytef *>(const_cast<std::byte *>(data.data()));
        z.avail_in = static_cast<uInt>(data.size());
        do {
            z.next_out = reinterpret_cast<Bytef *>(buffer.data());
            z.avail_out = static_cast<uInt>(buffer.size());
            int status = deflate(&z, last ? Z_FINISH : Z_NO_FLUSH);
            if (status != Z_OK && status != Z_STREAM_END) {
                throw std::runtime_error("TFRecord compression failure");
            }
            send(Bytes(buffer).first(buffer.size() - z.avail_out));
            if (status == Z_STREAM_END) {
                return;
            }
        } while (z.avail_in || last);
    }

    void begin() {
        if (!open) {
            throw std::logic_error("Closed or failed TFRecord writer");
        }
        open = false;
        poll(limits);
    }
};

Writer::Writer(io::Sink output, Compression c, Limits limits)
    : state_(std::make_unique<State>(std::move(output), c, limits)) {}

Writer::~Writer() = default;

void Writer::add(Bytes data) {
    auto &s = *state_;
    s.begin();
    auto remaining = s.limits.inflated - s.summary.inflated;
    limit(s.summary.records >= s.limits.records || data.size() > s.limits.payload ||
          remaining < 16 || data.size() > remaining - 16);
    if (s.codec == Compression::none) {
        limit(data.size() + uint64_t{16} > s.limits.encoded - s.summary.encoded);
    }
    auto len = little<uint64_t>(data.size());
    s.put(len);
    s.put(little(masked(extend(0, len))));
    uint32_t crc = 0;
    while (!data.empty()) {
        auto block = data.first(std::min(data.size(), s.buffer.size()));
        crc = extend(crc, block);
        s.put(block);
        s.summary.inflated += block.size();
        data = data.subspan(block.size());
    }
    s.put(little(masked(crc)));
    s.summary.inflated += 16;
    ++s.summary.records;
    s.open = true;
}

Summary Writer::finish() {
    auto &s = *state_;
    s.begin();
    s.put({}, true);
    return s.summary;
}

} // namespace didpix::fmt::record
