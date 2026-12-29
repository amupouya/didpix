#include <didpix/pipe/image.hpp>
#include <algorithm>
#include <cmath>
#include <cstring>

namespace didpix::pipe {

namespace {

geo::Extent2 extent(auto view) {
    return {static_cast<uint32_t>(view.cols()), static_cast<uint32_t>(view.rows())};
}

void check_plane(img::View source, const Sampling &sampling, Plane plane) {
    if (sampling.method > img::Sample::lanczos || sampling.border > img::Border::reflect ||
        !std::ranges::all_of(sampling.fill, [](double value) { return std::isfinite(value); })) {
        throw std::invalid_argument("Invalid sampling parameters");
    }
    if (plane == Plane::color) {
        return;
    }
    const auto fill = sampling.fill.front();
    const auto max_id = plane == Plane::validity              ? 1
                        : source.dtype() == tensor::DType::u8 ? 255
                                                              : 65535;
    if ((plane != Plane::categorical && plane != Plane::validity) ||
        source.format() != img::Format::gray || source.dtype() == tensor::DType::f32 ||
        sampling.method != img::Sample::nearest || std::trunc(fill) != fill || fill < 0 ||
        fill > max_id) {
        throw std::invalid_argument("Invalid mask storage, interpolation or fill ID");
    }
}

// Copy only active samples. Row padding may belong to a neighboring tile.
void copy_rows(img::View input, img::Writable output, std::stop_token stop) {
    for (int y = 0; y < input.rows(); ++y) {
        tensor::checkpoint(stop);
        const auto row = input.row(y);
        std::memcpy(output.row(y).data(), row.data(), row.size());
    }
}

struct Resample {
    img::View input;
    img::Writable output;
    const Sampling &sampling;
    std::stop_token stop;

    Placement operator()(Crop op) const {
        img::check(input, output, img::Change::extent);
        const auto placement = crop_map(extent(input), extent(output), op.left, op.top);
        copy_rows(input.roi(op.left, op.top, output.cols(), output.rows()), output, stop);
        return placement;
    }

    Placement operator()(Resize) const {
        auto map = img::resize(input, output, sampling.method);
        return {extent(input), extent(output), map, {}, {}, Loss::resample};
    }

    Placement operator()(Letterbox) const {
        if (sampling.border != img::Border::constant) {
            throw std::invalid_argument("Letterbox requires constant padding");
        }
        auto padding = img::letterbox(input, output, sampling.fill, sampling.method);
        return padded_map(extent(input), extent(output), padding);
    }

    Placement operator()(Pad op) const {
        auto map = img::pad(input, output, op.left, op.top, sampling.border, sampling.fill);
        geo::XYXY support{double(op.left), double(op.top), double(op.left + input.cols()),
                          double(op.top + input.rows())};
        return {extent(input), extent(output), map, {}, support};
    }

    Placement operator()(Reflect op) const {
        return {extent(input), extent(output),
                img::flip(input, output, op.horizontal, op.vertical)};
    }

    Placement operator()(Orient op) const {
        return {extent(input), extent(output), img::orient(input, output, op.exif)};
    }

    Placement operator()(const Project &op) const {
        img::warp(input, output, op.map, sampling.method, sampling.border, sampling.fill);
        return {extent(input), extent(output), op.map, {}, {}, Loss::resample};
    }
};

} // namespace

Placement transform(img::View source, img::Writable dest, const Warp &warp, Sampling sampling,
                    Plane plane, std::stop_token stop) {
    tensor::checkpoint(stop);
    check_plane(source, sampling, plane);
    return std::visit(Resample{source, dest, sampling, stop}, warp);
}

std::vector<Region> mosaic(Origin origin, img::View base, img::Writable dest,
                           std::span<const Donor> donors, Overlap overlap, size_t limit,
                           std::stop_token stop) {
    tensor::checkpoint(stop);
    if (donors.size() > limit) {
        throw std::length_error("Too many mosaic inputs");
    }
    if (overlap != Overlap::reject && overlap != Overlap::last_wins) {
        throw std::invalid_argument("Unknown overlap policy");
    }
    img::check(base, dest);
    std::vector<Region> regions{{origin, {0, 0, double(base.cols()), double(base.rows())}, 1}};
    // Validate every placement before the first write, including aliases
    // between a late donor and a previously written destination tile.
    for (const auto &donor : donors) {
        tensor::checkpoint(stop);
        img::check(donor.image, dest, img::Change::extent);
        if (donor.left < 0 || donor.top < 0 || donor.left > base.cols() - donor.image.cols() ||
            donor.top > base.rows() - donor.image.rows()) {
            throw std::invalid_argument("Donor outside canvas");
        }
        const geo::XYXY support{double(donor.left), double(donor.top),
                                double(donor.left + donor.image.cols()),
                                double(donor.top + donor.image.rows())};
        if (overlap == Overlap::reject) {
            for (size_t i = 1; i < regions.size(); ++i) {
                if (geo::intersection(support, regions[i].support)) {
                    throw std::invalid_argument("Overlapping mosaic donors");
                }
            }
        }
        regions.push_back({donor.origin, support, 1});
    }
    copy_rows(base, dest, stop);
    for (const auto &donor : donors) {
        copy_rows(donor.image,
                  dest.roi(donor.left, donor.top, donor.image.cols(), donor.image.rows()), stop);
    }
    return regions;
}

std::array<Region, 2> mix(Origin first, img::View base, Origin second, img::View donor,
                          img::Writable dest, double weight) {
    img::blend(base, donor, dest, weight);
    const geo::XYXY frame{0, 0, double(dest.cols()), double(dest.rows())};
    return {Region{first, frame, 1 - weight}, Region{second, frame, weight}};
}

bool occlude(img::View base, img::Writable dest, const mask::Runs &mask, img::Paint paint,
             std::stop_token stop) {
    img::paint(base, dest, mask, paint, stop);
    return paint.opacity == 255 && !mask.spans().empty();
}

} // namespace didpix::pipe
