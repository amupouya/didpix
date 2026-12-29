#pragma once

/// @file
/// @brief Numeric NPY and named NPZ members, plus explicitly described raw arrays.

#include <didpix/media/probe.hpp>
#include <didpix/tensor/view.hpp>
#include <bit>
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
[[nodiscard]] Bytes encode_raw(tensor::View values, tensor::Order order = tensor::Order::row,
                               std::endian endian = std::endian::native, const Limits &limits = {});
/// NPY v1–3 numeric scalars and arrays. Object, structured and executable
/// data are never loaded. Inspect does not read the array body.
[[nodiscard]] ArrayInfo inspect_npy(io::Reader input, const Limits &limits = {});
[[nodiscard]] tensor::Tensor npy(io::Reader input, const Limits &limits = {});
[[nodiscard]] Bytes encode_npy(tensor::View input, const Limits &limits = {});
struct NamedArray {
    std::string name;
    tensor::View values;
};
/// NPZ names omit the .npy suffix. Entries are never extracted to disk.
[[nodiscard]] std::vector<std::string> members(io::Reader input, const Limits &limits = {});
[[nodiscard]] tensor::Tensor npz(io::Reader input, std::string_view name,
                                 const Limits &limits = {});
[[nodiscard]] Bytes encode_npz(std::span<const NamedArray> arrays, const Limits &limits = {});
} // namespace didpix::media
