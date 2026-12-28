#pragma once

/// @file
/// @brief Staged file writes with explicit destination replacement policy.

#include <didpix/io/stream.hpp>
#include <filesystem>

namespace didpix::io {

/// Creation protects an existing path. Replacement must be requested explicitly.
enum class Publish : std::uint8_t { create, replace };

/// Call the sink synchronously, in order, and only during the producer call.
/// A successful return finishes the payload. Throw to abandon it.
using Producer = std::function<void(const Sink &)>;

/// Stage a new regular file in a trusted destination directory. Publish it
/// only after producer success, file flush and close. Create never replaces
/// an existing entry, even under contention. Explicit replacement installs
/// a new file, without inheriting the old inode's permissions or metadata.
/// Requires same-directory atomic rename or no-clobber publication support.
/// No directory durability, revision check or multi-file transaction implied.
/// Cancellation is checked between writes and before the publication call.
/// Returns the number of published bytes. OS errors throw std::system_error.
std::uint64_t atomic(const std::filesystem::path &path, std::uint64_t max_bytes,
                     const Producer &produce, Publish mode = Publish::create,
                     const std::stop_token &stop = {});

/// Publish an existing byte span without making an intermediate copy.
void save(const std::filesystem::path &path, std::span<const std::byte> bytes,
          Publish mode = Publish::create, const std::stop_token &stop = {});

} // namespace didpix::io
