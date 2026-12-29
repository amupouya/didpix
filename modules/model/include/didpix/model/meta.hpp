#pragma once
/// @file
/// @brief Immutable model bytes, version metadata and explicit external weight ranges.

#include <didpix/io/reader.hpp>
#include <map>
#include <string>

namespace didpix::model {
using Properties = std::map<std::string, std::string>;

struct Metadata {
    std::string name, producer, producer_version, domain, description;
    std::int64_t ir, version;
    Properties properties;
    std::map<std::string, std::int64_t> opsets;
};

/// Own a snapshot of the unread suffix. The digest covers exactly these bytes.
class Artifact {
public:
    explicit Artifact(io::Reader reader, std::size_t limit = 1u << 28, std::stop_token stop = {});

    [[nodiscard]] std::span<const std::byte> bytes() const & noexcept { return bytes_; }

    std::span<const std::byte> bytes() const && = delete;

    [[nodiscard]] const std::string &digest() const & noexcept { return digest_; }

    const std::string &digest() const && = delete;

private:
    std::vector<std::byte> bytes_;
    std::string digest_;
};

/// Locations identify caller-supplied resources. No filesystem lookup occurs.
struct External {
    std::string tensor, location;
    io::Range range;
    std::string checksum = {};
};

/// Parse ONNX location, offset, length and optional SHA-1 file checksum.
/// Numeric tensors have a known encoded length even if length is omitted.
[[nodiscard]] External external(std::string tensor, const Properties &fields, std::uint64_t bytes);
using Files = std::map<std::string, Artifact>;

/// Validate every slice and hash each checksummed resource at most once.
void verify(std::span<const External> manifest, const Files &files, std::stop_token stop = {});
} // namespace didpix::model
