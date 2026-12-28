#pragma once

/// @file
/// @brief Shared read-only file handles with independent positional reads.

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <span>
#include <stop_token>

namespace didpix::io {

/// One read-only regular file handle shared across copies. Offsets are
/// independent, including concurrent reads. The extent is fixed at open.
/// Replacing a path does not retarget an open handle. In-place changes
/// may be visible, so the caller still owns revision checks.
class File {
public:
    /// Open the path once and capture its byte extent.
    explicit File(const std::filesystem::path &path);

    /// Return the length observed at open time.
    [[nodiscard]] std::uint64_t size() const;

    /// Fill up to the captured end. An offset beyond it is an error.
    /// Truncation, cancellation and OS failures throw std::system_error.
    /// Discard partially filled output on failure.
    std::size_t read_at(std::uint64_t offset, std::span<std::byte> output,
                        const std::stop_token &stop = {}) const;

private:
    struct State;
    std::shared_ptr<State> state_;
};

} // namespace didpix::io
