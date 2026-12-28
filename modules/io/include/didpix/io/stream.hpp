#pragma once

/// @file
/// @brief Synchronous, cancellable transfers with bounded working storage.

#include <didpix/io/reader.hpp>
#include <functional>
#include <iosfwd>

namespace didpix::io {

/// A sink accepts the entire chunk or throws. The span expires on return.
/// Do not modify the source, retain the span or reenter the transfer.
using Sink = std::function<void(std::span<const std::byte>)>;

/// Deliver exactly count bytes in chunks capped by scratch.size(). Memory
/// sources are borrowed directly. File input uses the caller's scratch.
/// A cursor advances only after each accepted chunk. A stop request
/// between chunks throws std::system_error with errc::operation_canceled.
void transfer(Reader &input, std::uint64_t count, std::span<std::byte> scratch, const Sink &sink,
              const std::stop_token &stop = {});

/// Exact transfer from nonseekable input. A failed chunk may already
/// have been consumed. Short input fails without forwarding that chunk.
void transfer(std::istream &input, std::uint64_t count, std::span<std::byte> scratch,
              const Sink &sink, const std::stop_token &stop = {});

/// Forward one binary chunk without flushing. Stream errors propagate.
void write(std::ostream &output, std::span<const std::byte> bytes);

} // namespace didpix::io
