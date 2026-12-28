#include <didpix/buf/batch.hpp>
#include <didpix/buf/size.hpp>

#include <algorithm>
#include <bit>
#include <memory>

namespace didpix::buf {

std::size_t batch_size(std::size_t remaining, Limits limits, std::size_t per_row,
                       std::size_t fixed) {
    if (!remaining)
        return 0;
    if (!limits.rows || fixed > limits.bytes || per_row > limits.bytes - fixed)
        throw std::length_error("Batch cannot fit a single row");

    // Bound the count before multiplication, even for an unbounded-size input.
    const auto rows = std::min(remaining, limits.rows);
    return per_row ? std::min(rows, (limits.bytes - fixed) / per_row) : rows;
}

std::size_t workspace_size(std::size_t payload, std::size_t alignment) {
    if (!std::has_single_bit(alignment))
        throw std::invalid_argument("Alignment must be a nonzero power of two");
    return payload ? add(payload, alignment - 1) : 0;
}

std::span<std::byte> workspace(std::span<std::byte> storage, std::size_t payload,
                               std::size_t alignment) {
    if (!std::has_single_bit(alignment))
        throw std::invalid_argument("Alignment must be a nonzero power of two");
    if (!payload)
        return storage.first(0);

    void *start = storage.data();
    auto space = storage.size();
    if (payload > space || !std::align(alignment, payload, start, space))
        throw std::length_error("Insufficient aligned workspace");
    // std::align removes padding from space, leaving the payload included.
    return storage.subspan(storage.size() - space, payload);
}

} // namespace didpix::buf
