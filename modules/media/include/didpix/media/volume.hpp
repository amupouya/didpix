#pragma once

/// @file
/// @brief Oriented dense or sparse voxel observations with owned storage.

#include <didpix/media/probe.hpp>
#include <didpix/scene/volume.hpp>
#include <didpix/tensor/view.hpp>

namespace didpix::media {

/// The grid starts at the outer corner. Physical lengths use frame units.
/// Numeric values follow [Z,Y,X] or [Z,Y,X,C]. Occupancy is independent.
struct GridInfo {
    scene::Source source;
    geo::Frame frame;
    geo::Cell shape;
    geo::Point3 origin;
    geo::Vec3 spacing;
    geo::Rotation orientation = {};
};

/// The scene view borrows the owned tensor and retains the canonical runs.
/// Move the owner to transfer storage without copying the voxel payload.
class VolumeFile {
public:
    VolumeFile(GridInfo info, std::optional<tensor::Tensor> values,
               std::optional<scene::Occupancy> occupancy = {});
    VolumeFile(VolumeFile &&) = default;
    VolumeFile &operator=(VolumeFile &&) = default;

    [[nodiscard]] const scene::Volume &view() const & noexcept { return view_; }

    const scene::Volume &view() const && = delete;

    [[nodiscard]] const GridInfo &info() const & noexcept { return info_; }

    const GridInfo &info() const && = delete;

    /// Borrow the numeric voxel payload when the volume provides one.
    [[nodiscard]] std::optional<tensor::View> values() const &;
    std::optional<tensor::View> values() const && = delete;

private:
    GridInfo info_;
    std::optional<tensor::Tensor> data_;
    scene::Volume view_;
};

/// NPZ vectors encode source, frame, shape and physical transform. Optional
/// known and occupied runs are paired uint32 rows ordered as Z,Y,X0,X1.
[[nodiscard]] VolumeFile read_volume(io::Reader input, const Limits &limits = {});

/// Serialize the grid and supplied payloads within the encoded byte budget.
[[nodiscard]] Bytes encode_volume(const VolumeFile &file, const Limits &limits = {});

} // namespace didpix::media
