#pragma once

/// @file
/// @brief Checked TFRecord framing over opaque payloads and sequential compressed shards.

#include <didpix/io/reader.hpp>
#include <didpix/io/range.hpp>
#include <didpix/io/stream.hpp>
#include <memory>
#include <stdexcept>
#include <vector>

namespace didpix::fmt::record {

enum class Compression { none, gzip, zlib };

struct Limits {
    std::uint64_t encoded = UINT64_MAX, inflated = UINT64_MAX, payload = 256u << 20;
    std::size_t records = 1u << 24;
    std::size_t index_bytes = 256u << 20;
    std::stop_token stop = {};
};

enum class Fault { length_crc, payload_crc, header, data, trailer, compression };

struct Corrupt : std::runtime_error {
    Fault fault;
    std::uint64_t offset;
    Corrupt(Fault fault, std::uint64_t offset);
};

struct Frame {
    std::size_t ordinal;

    /// Offset of the header in the uncompressed stream, relative to this shard.
    std::uint64_t logical;
    std::uint64_t length;

    /// A physical payload range exists only for uncompressed input.
    std::optional<io::Range> payload;
};

struct Summary {
    std::size_t records = 0;
    std::uint64_t encoded = 0, inflated = 0;
};

using Bytes = std::span<const std::byte>;
using Receive = std::function<void(const Frame &, Bytes)>;

/// Check framing and both checksums. Without a receiver, scratch stays
/// bounded by two fixed blocks. A received payload expires on return.
/// A late stream error does not revoke previously accepted records.
[[nodiscard]] Summary scan(io::Reader input, Compression codec = Compression::none,
                           const Receive &receive = {}, const Limits &limits = {});

/// Fully validate a seekable shard and retain its exact window. Memory
/// sources must stay immutable and alive. File versions are pinned by the caller.
class Index {
public:
    explicit Index(io::Reader input, const Limits &limits = {});

    [[nodiscard]] std::size_t size() const noexcept { return ranges_.size(); }

    /// Open the payload of an indexed record by its zero-based position.
    [[nodiscard]] io::Reader read(std::size_t ordinal) const;

    /// Return the byte interval associated with the selected record.
    [[nodiscard]] io::Range range(std::size_t ordinal) const;

private:
    io::Reader input_;
    std::vector<io::Range> ranges_;
};

/// Stream records into one shard. Finish explicitly to flush compression.
/// Any failed write invalidates the writer. Destruction never publishes bytes.
class Writer {
public:
    explicit Writer(io::Sink sink, Compression codec = Compression::none, Limits limits = {});
    ~Writer();

    /// Append a framed payload to the current stream.
    void add(Bytes payload);

    /// Complete the stream and return its final counts and sizes.
    [[nodiscard]] Summary finish();

private:
    struct State;
    std::unique_ptr<State> state_;
};

} // namespace didpix::fmt::record
