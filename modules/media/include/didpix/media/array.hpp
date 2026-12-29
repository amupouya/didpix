#pragma once

/// @file
/// @brief Numeric NPY and named NPZ members, plus explicitly described raw arrays.

#include <didpix/media/probe.hpp>
#include <didpix/tensor/view.hpp>
#include <bit>
#include <map>
#include <array>
#include <cstring>
#include <type_traits>
#include <string>

namespace didpix::media {

struct ArrayInfo {
    tensor::DType type;
    tensor::Shape shape;
    tensor::Order order = tensor::Order::row;
    std::endian endian = std::endian::native;
    std::uint64_t offset = 0;
};

/// Offsets are relative to the input cursor. A raw window must end exactly
/// after the payload. Opposite-endian samples are converted once on input.
[[nodiscard]] tensor::Tensor raw(io::Reader input, const ArrayInfo &info,
                                 const Limits &limits = {});

/// Serialize logical samples using the requested storage order and byte order.
[[nodiscard]] Bytes encode_raw(tensor::View values, tensor::Order order = tensor::Order::row,
                               std::endian endian = std::endian::native, const Limits &limits = {});

/// NPY v1–3 numeric scalars and arrays. Object, structured and executable
/// data are never loaded. Inspect does not read the array body.
[[nodiscard]] ArrayInfo inspect_npy(io::Reader input, const Limits &limits = {});

/// Load a supported numeric NPY payload into an owned tensor.
[[nodiscard]] tensor::Tensor npy(io::Reader input, const Limits &limits = {});

/// Encode the tensor with its numeric dtype and shape in the NPY header.
[[nodiscard]] Bytes encode_npy(tensor::View input, const Limits &limits = {});

struct NamedArray {
    std::string name;
    tensor::View values;
};

/// NPZ names omit the .npy suffix. Entries are never extracted to disk.
[[nodiscard]] std::vector<std::string> members(io::Reader input, const Limits &limits = {});

/// Decode a single named member without extracting files to disk.
[[nodiscard]] tensor::Tensor npz(io::Reader input, std::string_view name,
                                 const Limits &limits = {});

/// Decode a complete flat archive once, sharing one aggregate payload budget.
/// Unknown keys can be rejected by the caller before interpreting their data.
using Arrays = std::map<std::string, tensor::Tensor, std::less<>>;

/// Load all named arrays subject to the aggregate decoding budget.
[[nodiscard]] Arrays read_npz(io::Reader input, const Limits &limits = {});

/// Pack named tensor views as NPY members of one in-memory archive.
[[nodiscard]] Bytes encode_npz(std::span<const NamedArray> arrays, const Limits &limits = {});

/// Borrow a fixed-size identity or measurement vector for an NPZ entry.
template <class T, std::size_t N>
    requires(std::is_same_v<T, std::uint64_t> || std::is_same_v<T, double>)
[[nodiscard]] NamedArray field(std::string name, std::array<T, N> &data) {
    return {std::move(name),
            {std::as_bytes(std::span(data)),
             std::is_same_v<T, double> ? tensor::DType::f64 : tensor::DType::u64,
             tensor::Layout({N})}};
}

/// Require a named vector with exact dimensions and dtype before copying.
template <class T, std::size_t N>
    requires(std::is_same_v<T, std::uint64_t> || std::is_same_v<T, double>)
[[nodiscard]] std::array<T, N> field(const Arrays &arrays, std::string_view key) {
    auto it = arrays.find(key);
    if (it == arrays.end()) {
        throw Corrupt("Missing NPZ vector");
    }
    auto v = it->second.read();
    if (v.dtype() != (std::is_same_v<T, double> ? tensor::DType::f64 : tensor::DType::u64) ||
        v.layout().shape() != tensor::Shape{N}) {
        throw Corrupt("Invalid NPZ vector");
    }
    std::array<T, N> data{};
    if constexpr (N > 0) {
        std::memcpy(data.data(), v.flat().data(), N * sizeof(T));
    }
    return data;
}

} // namespace didpix::media
