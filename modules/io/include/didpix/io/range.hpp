#pragma once

/// @file
/// @brief Checked byte intervals and cursor arithmetic for large inputs.

#include <cstddef>
#include <cstdint>

namespace didpix::io {

/// A half-open byte interval. File offsets stay 64-bit even on narrow hosts.
/// The exclusive end must be representable. Empty suffixes are valid.
class Range {
public:
    /// Reject a length whose exclusive end would overflow the offset type.
    Range(std::uint64_t offset, std::uint64_t length);

    [[nodiscard]] std::uint64_t offset() const noexcept { return offset_; }

    [[nodiscard]] std::uint64_t size() const noexcept { return size_; }

    [[nodiscard]] std::uint64_t end() const noexcept { return offset_ + size_; }

    /// Translate a relative interval. Reject requests beyond either boundary.
    [[nodiscard]] Range sub(std::uint64_t offset, std::uint64_t length) const;

    /// Check the allocation limit before narrowing a length to the host size.
    [[nodiscard]] std::size_t count(std::size_t limit) const;
    bool operator==(const Range &) const = default;

private:
    std::uint64_t offset_, size_;
};

/// Anchor a signed seek at the start, current cursor or exclusive end.
enum class Origin : std::uint8_t { begin, current, end };

/// Resolve a seek within [0,size], including the most negative displacement.
[[nodiscard]] std::uint64_t position(std::uint64_t size, std::uint64_t current, std::int64_t delta,
                                     Origin origin);

} // namespace didpix::io
