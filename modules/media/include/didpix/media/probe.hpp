#pragma once

/// @file
/// @brief Bounded signature detection and limits shared by media operations.

#include <didpix/io/reader.hpp>
#include <stdexcept>
#include <vector>
#include <string_view>

namespace didpix::media {

using Bytes = std::vector<std::byte>;
enum class Format {
    unknown,
    png,
    jpeg,
    webp,
    tiff,
    npy,
    zip,
    npz,
    raw,
    iso,
    matroska,
    avi,
    ply,
    pcd,
    las,
    laz,
    obj,
    gltf,
    glb
};

/// Distinguish invalid data from a well-formed encoding outside this profile.
struct Unsupported : std::runtime_error {
    using std::runtime_error::runtime_error;
};

struct Corrupt : std::runtime_error {
    using std::runtime_error::runtime_error;
};

/// Independent ceilings for an encoded buffer, decoded payload, header and
/// record count. Codec-internal allocations are separate from logical sizes.
struct Limits {
    std::size_t encoded = 256u << 20, decoded = 512u << 20, header = 1u << 20, records = 1u << 24;
    std::stop_token stop = {};

    /// Reject overflow before multiplying or narrowing an external size.
    std::size_t check(std::uint64_t count, std::size_t width, std::size_t ceiling) const;

    /// Check for cancellation between bounded reads or decoding steps.
    void checkpoint() const;
};

/// Operations offered by a particular codec profile. Recognition alone
/// does not establish that an arbitrary stream can be decoded.
struct Capabilities {
    bool read = false, write = false, region = false, seek = false;
};

/// Operations in the corresponding DidPix format profile. Independent of
/// installed codecs and the selected build targets. Seek refers to video PTS.
[[nodiscard]] Capabilities capabilities(Format format) noexcept;

/// Inspect at most 512 bytes from the current cursor. Never consume the
/// caller's input. ZIP alone cannot prove NPZ, and raw bytes have no magic.
[[nodiscard]] Format probe(io::Reader input, const Limits &limits = {});

/// A suffix is only a hint, particularly for text and headerless formats.
[[nodiscard]] Format hint(std::string_view path);

/// Borrow a memory window or own the exact remaining file payload.
class Input {
public:
    explicit Input(io::Reader source, const Limits &limits);

    /// Borrow encoded bytes for the lifetime of this input.
    [[nodiscard]] std::span<const std::byte> bytes() const &;
    std::span<const std::byte> bytes() const && = delete;

private:
    Bytes owned_;
    std::span<const std::byte> borrowed_;
};

} // namespace didpix::media
