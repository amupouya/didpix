#pragma once

/// @file
/// @brief Bounded file and memory cursors with independent subwindows.

#include <didpix/io/file.hpp>
#include <didpix/io/range.hpp>
#include <optional>
#include <variant>
#include <vector>

namespace didpix::io {

/// A copy has its own cursor. File handles are retained. Borrowed bytes
/// must remain alive and unchanged for all readers and derived windows.
class Reader {
public:
    /// Share the open file handle while keeping an independent cursor.
    explicit Reader(const File &file);

    /// Borrow the byte span. Its storage must outlive all derived readers.
    explicit Reader(std::span<const std::byte> bytes);

    [[nodiscard]] std::uint64_t size() const noexcept { return range_.size(); }

    /// Report the byte position relative to this window's beginning.
    [[nodiscard]] std::uint64_t tell() const noexcept { return cursor_; }

    [[nodiscard]] std::uint64_t remaining() const noexcept { return size() - cursor_; }

    /// Relative to the start of this window. The child starts at zero.
    [[nodiscard]] Reader window(Range relative) const;

    /// Returns the unread suffix without copying for a memory source.
    [[nodiscard]] std::optional<std::span<const std::byte>> borrowed() const;

    /// Seek to an absolute position within this window, including its end.
    void seek(std::uint64_t offset);

    /// Apply a signed displacement without leaving this window.
    void seek(std::int64_t delta, Origin origin);

    /// Transfer up to the window end. Reject writes overlapping borrowed input.
    /// Failed reads leave the cursor unchanged. Discard output on a file error.
    std::size_t read(std::span<std::byte> output, const std::stop_token &stop = {});

    /// Reject a known short source before touching the destination.
    void exact(std::span<std::byte> output, const std::stop_token &stop = {});

    /// Allocate only after validating the extent, cancellation and explicit cap.
    [[nodiscard]] std::vector<std::byte> take(std::uint64_t count, std::size_t max_bytes,
                                              const std::stop_token &stop = {});

private:
    std::variant<File, std::span<const std::byte>> source_;
    Range range_;
    std::uint64_t cursor_ = 0;
};

} // namespace didpix::io
