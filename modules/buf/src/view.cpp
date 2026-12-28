#include "alignment.hpp"
#include <didpix/buf/view.hpp>

#include <cstdint>

namespace didpix::buf {

void check_storage(std::span<const std::byte> storage, std::size_t required,
                   std::size_t alignment) {
    detail::check_alignment(alignment);
    if (required > storage.size()) {
        throw std::length_error("Insufficient byte capacity");
    }
    if (required && reinterpret_cast<std::uintptr_t>(storage.data()) % alignment) {
        throw std::invalid_argument("Misaligned buffer address");
    }
}

namespace detail {

namespace {

void check_separation(std::span<const std::size_t> shape, std::span<const std::ptrdiff_t> strides) {
    // Each step must skip the complete extent of all faster axes. This
    // sufficient test handles padding, permutations and reversals without
    // sorting, allocating scratch, or visiting the underlying elements.
    for (std::size_t i = 0; i < shape.size(); ++i) {
        if (shape[i] == 1) {
            continue;
        }
        const auto step = magnitude(strides[i]);
        std::size_t inner = 0;
        for (std::size_t j = 0; j < shape.size(); ++j) {
            const auto other = magnitude(strides[j]);
            if (i != j && other <= step) {
                inner += (shape[j] - 1) * other;
            }
        }
        if (inner >= step) {
            throw std::invalid_argument("Writable view requires separated strides");
        }
    }
}

} // namespace

Layout inspect(std::span<const std::size_t> shape, std::span<const std::ptrdiff_t> strides,
               std::size_t origin, std::size_t capacity, bool writable) {
    if (shape.size() != strides.size()) {
        throw std::invalid_argument("Shape and stride ranks differ");
    }
    if (origin > capacity) {
        throw std::length_error("View origin exceeds storage");
    }
    for (auto extent : shape) {
        if (!extent) {
            return {0, origin, 0, true};
        }
    }

    // Check negative and positive reach separately. Their difference would
    // hide an out-of-bounds endpoint on a layout with mixed stride signs.
    std::size_t before = 0, after = 0, pitch = 1;
    bool contiguous = true;
    for (auto i = shape.size(); i > 0;) {
        --i;
        if (shape[i] == 1) {
            continue;
        }
        const auto step = magnitude(strides[i]);
        auto &reach = strides[i] < 0 ? before : after;
        reach = add(reach, mul(shape[i] - 1, step));
        contiguous &= strides[i] > 0 && step == pitch;
        pitch = mul(pitch, shape[i]);
    }
    if (before > origin || after >= capacity - origin) {
        throw std::length_error("View extends beyond storage");
    }

    if (writable && !contiguous) {
        check_separation(shape, strides);
    }
    return {pitch, origin - before, before + after + 1, contiguous};
}

} // namespace detail

} // namespace didpix::buf
