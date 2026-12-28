#pragma once

#include <didpix/tensor/view.hpp>
#include <variant>

namespace didpix::tensor {

/// Opaque external storage. The backend defines the positive device kind,
/// device ordinal and nonzero allocation identity. Offsets count bytes.
/// Identical allocations on the same device must use the same identity.
struct Region {
    std::uint32_t kind, index;
    std::uint64_t allocation;
    std::size_t offset = 0;
};

/// Compact row-major slice of a live external allocation. Capacity is the
/// whole allocation length in bytes, including any prefix before offset.
struct DeviceView {
    Region region;
    std::size_t capacity;
    DType dtype;
    Shape shape;
    bool read_only = false;
};

using Source = std::variant<std::span<const std::byte>, Region>;
using Target = std::variant<std::span<std::byte>, Region>;

/// Complete the whole byte request before returning, or throw. The provider
/// must reject unsupported routes. No callback may retain borrowed addresses.
using Backend = std::function<void(Source, Target, std::size_t)>;

struct Transfer {
    std::size_t bytes, calls; ///< Logical bytes and external backend calls.
};

/// CPU transfers accept checked strided views. External routes require
/// compact host data and a matching type and shape. A transfer budget is
/// the maximum bytes per synchronous request. Each request ends on an
/// element boundary. On a stop or backend error discard the destination.
[[nodiscard]] Transfer transfer(const View &source, const Writable &dest,
                                const std::stop_token &stop = {});
[[nodiscard]] Transfer transfer(const View &source, const DeviceView &dest, const Backend &backend,
                                std::size_t max_bytes, const std::stop_token &stop = {});
[[nodiscard]] Transfer transfer(const DeviceView &source, const Writable &dest,
                                const Backend &backend, std::size_t max_bytes,
                                const std::stop_token &stop = {});
[[nodiscard]] Transfer transfer(const DeviceView &source, const DeviceView &dest,
                                const Backend &backend, std::size_t max_bytes,
                                const std::stop_token &stop = {});

} // namespace didpix::tensor
