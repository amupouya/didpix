#include <didpix/io/stream.hpp>
#include <algorithm>
#include <istream>
#include <limits>
#include <ostream>
#include <stdexcept>
#include <system_error>

namespace didpix::io {

namespace {

void validate(std::uint64_t count, std::span<std::byte> scratch, const Sink &sink) {
    if (!sink) {
        throw std::invalid_argument("Missing byte sink");
    }
    if (count && scratch.empty()) {
        throw std::length_error("Empty transfer buffer");
    }
}

void checkpoint(const std::stop_token &stop) {
    if (stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}

std::size_t next(std::uint64_t count, std::size_t cap) {
    return static_cast<std::size_t>(
        std::min<std::uint64_t>({count, cap, std::numeric_limits<std::streamsize>::max()}));
}

} // namespace

void transfer(Reader &input, std::uint64_t count, std::span<std::byte> scratch, const Sink &sink,
              const std::stop_token &stop) {
    validate(count, scratch, sink);
    if (count > input.remaining()) {
        throw std::out_of_range("Transfer exceeds window");
    }

    // Advance the caller's cursor only after the sink accepts a chunk. A rejected chunk remains
    // available for retry.
    auto cursor = input;
    while (count) {
        checkpoint(stop);
        const auto n = next(count, scratch.size());
        if (auto bytes = cursor.borrowed()) {
            sink(bytes->first(n));
            cursor.seek(cursor.tell() + n);
        } else {
            auto chunk = scratch.first(n);
            cursor.exact(chunk, stop);
            checkpoint(stop);
            sink(chunk);
        }
        input.seek(cursor.tell());
        count -= n;
    }
}

void transfer(std::istream &input, std::uint64_t count, std::span<std::byte> scratch,
              const Sink &sink, const std::stop_token &stop) {
    validate(count, scratch, sink);
    while (count) {
        checkpoint(stop);
        const auto n = next(count, scratch.size());
        if (!input.read(reinterpret_cast<char *>(scratch.data()),
                        static_cast<std::streamsize>(n))) {
            throw std::ios_base::failure("Incomplete stream read");
        }
        checkpoint(stop);
        sink(scratch.first(n));
        count -= n;
    }
}

void write(std::ostream &output, std::span<const std::byte> bytes) {
    while (!bytes.empty()) {
        auto n = next(bytes.size(), bytes.size());
        if (!output.write(reinterpret_cast<const char *>(bytes.data()),
                          static_cast<std::streamsize>(n))) {
            throw std::ios_base::failure("Incomplete stream write");
        }
        bytes = bytes.subspan(n);
    }
}

} // namespace didpix::io
