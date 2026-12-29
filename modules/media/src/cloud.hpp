#pragma once

#include <didpix/media/cloud.hpp>
#include <istream>

namespace didpix::media::cloud {

using Type = tensor::DType;

// The header determines each column's scalar type and width before any batch storage is
// allocated.
struct Spec {
    std::string name;
    Type type;
    std::size_t components = 1;
};

Points allocate(std::span<const Spec> fields, std::uint64_t first, std::size_t count,
                const Limits &limits);
void las(std::istream &input, size_t batch, const PointSink &sink, const Limits &limits);
Bytes write_las(const Points &points, bool compress, Quantization lattice, const Limits &limits);

} // namespace didpix::media::cloud
