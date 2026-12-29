#pragma once

/// @file
/// @brief Bounded point record streams with typed, named attributes.

#include <didpix/media/probe.hpp>
#include <didpix/scene/attr.hpp>
#include <functional>
#include <array>

namespace didpix::media {

struct PointField {
    std::string name;
    tensor::Tensor values;
};

/// Each field is a compact N or N x K column. The original source row
/// equals first + local row, independently of any filtering by the caller.
struct Points {
    std::uint64_t first;
    std::size_t count;
    std::vector<PointField> fields;

    /// Associate the batch columns with their sensor source and original point offsets.
    [[nodiscard]] scene::Attributes attributes(scene::Source source) const &;
    scene::Attributes attributes(scene::Source) const && = delete;
};

using PointSink = std::function<void(Points &&)>;

/// Decode in original order. PLY and PCD retain unknown numeric fields.
/// LAS/LAZ expose scaled coordinates and acquisition fields, not file VLRs.
/// The sink may retain a batch by moving it. Completed batches survive failure.
void read_cloud(io::Reader input, std::size_t batch, const PointSink &sink,
                const Limits &limits = {});

struct Quantization {
    std::array<double, 3> step{0.001, 0.001, 0.001};
    std::array<double, 3> offset{};
};

/// Binary PLY/PCD or LAS 1.2 point format 3. LAS rounds to the supplied
/// lattice. Unsupported fields fail explicitly instead of being discarded.
[[nodiscard]] Bytes encode_cloud(const Points &points, Format format, const Limits &limits = {},
                                 Quantization lattice = {});

} // namespace didpix::media
