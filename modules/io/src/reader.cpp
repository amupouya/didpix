#include <didpix/io/reader.hpp>
#include <didpix/buf/access.hpp>
#include <algorithm>
#include <stdexcept>
#include <system_error>

namespace didpix::io {

namespace {

void checkpoint(const std::stop_token &stop) {
    if (stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}

} // namespace

Reader::Reader(const File &file) : source_(file), range_(0, file.size()) {}

Reader::Reader(std::span<const std::byte> bytes) : source_(bytes), range_(0, bytes.size()) {}

Reader Reader::window(Range part) const {
    // A nested window shares the underlying resource but has its own origin and independent
    // cursor.
    Reader result = *this;
    result.range_ = range_.sub(part.offset(), part.size());
    result.cursor_ = 0;
    return result;
}

std::optional<std::span<const std::byte>> Reader::borrowed() const {
    const auto *bytes = std::get_if<std::span<const std::byte>>(&source_);
    if (!bytes) {
        return std::nullopt;
    }
    return bytes->subspan(static_cast<std::size_t>(range_.offset() + cursor_),
                          static_cast<std::size_t>(remaining()));
}

void Reader::seek(std::uint64_t offset) {
    if (offset > size()) {
        throw std::out_of_range("Seek outside window");
    }
    cursor_ = offset;
}

void Reader::seek(std::int64_t delta, Origin origin) {
    cursor_ = position(size(), cursor_, delta, origin);
}

std::size_t Reader::read(std::span<std::byte> output, const std::stop_token &stop) {
    checkpoint(stop);
    const auto n = static_cast<std::size_t>(std::min<std::uint64_t>(remaining(), output.size()));
    if (!n) {
        return 0;
    }
    auto dest = output.first(n);
    if (auto bytes = borrowed()) {
        buf::disjoint(std::get<std::span<const std::byte>>(source_), dest);
        std::copy_n(bytes->data(), n, dest.data());
    } else {
        const auto &file = std::get<File>(source_);
        if (file.read_at(range_.offset() + cursor_, dest, stop) != n) {
            throw std::system_error(std::make_error_code(std::errc::io_error),
                                    "Incomplete input read");
        }
    }
    cursor_ += n;
    return n;
}

void Reader::exact(std::span<std::byte> output, const std::stop_token &stop) {
    if (output.size() > remaining()) {
        throw std::out_of_range("Insufficient bytes in window");
    }
    read(output, stop);
}

std::vector<std::byte> Reader::take(std::uint64_t count, std::size_t max_bytes,
                                    const std::stop_token &stop) {
    checkpoint(stop);
    const auto part = range_.sub(cursor_, count);
    std::vector<std::byte> result(part.count(max_bytes));
    exact(result, stop);
    return result;
}

} // namespace didpix::io
