#include <didpix/apps/cleaner/correct.hpp>
#include <climits>

namespace didpix::apps::cleaner {

namespace {

media::Image allocate(media::ImageInfo info, const media::Limits &limits) {
    if (!info.width || !info.height || info.width > INT_MAX || info.height > INT_MAX) {
        throw std::invalid_argument("Invalid image extent");
    }
    tensor::Shape shape{info.height, info.width};
    if (info.color != img::Format::gray) {
        shape.push_back(img::channels(info.color));
    }
    return {info, {info.type, std::move(shape), limits.decoded}};
}

} // namespace

Corrected correct(pipe::Origin origin, media::Image image, std::span<const pipe::Label> labels,
                  Correction options, media::Limits limits, pipe::LabelLimits label_limits) {
    limits.checkpoint();
    const auto info = image.info;
    const geo::Extent2 input{info.width, info.height};
    if (image.view().cols() != static_cast<int>(info.width) ||
        image.view().rows() != static_cast<int>(info.height) || image.view().dtype() != info.type) {
        throw std::invalid_argument("Decoded image description mismatch");
    }
    limits.check(info.size(), 1, limits.decoded);
    if (options.orientation < 1 || options.orientation > 8 ||
        options.sample > img::Sample::lanczos) {
        throw std::invalid_argument("Invalid image correction");
    }
    if (labels.size() > label_limits.shapes) {
        throw std::length_error("Too many annotations");
    }
    for (auto &row : labels) {
        if (row.origin != origin || row.shape.space.resource != origin.source) {
            throw std::invalid_argument("Label belongs to another image or revision");
        }
    }
    std::vector<pipe::MapStep> steps;
    auto oriented = info;
    if (options.orientation >= 5) {
        std::swap(oriented.width, oriented.height);
    }
    const geo::Extent2 middle{oriented.width, oriented.height};
    if (options.orientation != 1) {
        auto result = allocate(oriented, limits);
        auto map =
            img::orient(image.view(), {result.pixels.write(), info.color}, options.orientation);
        steps.push_back({1, {input, middle, map}});
        image = std::move(result);
    }
    auto output = options.size.value_or(middle);
    if (output.width != middle.width || output.height != middle.height) {
        limits.checkpoint();
        auto result = allocate({output.width, output.height, info.color, info.type}, limits);
        auto map = img::resize(image.view(), {result.pixels.write(), info.color}, options.sample);
        steps.push_back({2, {middle, output, map, {}, {}, pipe::Loss::resample}});
        image = std::move(result);
    }
    // Compose before mapping labels so masks are sampled only once.
    pipe::Path path(origin, input, std::move(steps), limits.stop);
    pipe::Placement placement{
        input, output, path.combined(),
        {},    {},     path.lossless() ? pipe::Loss::none : pipe::Loss::resample};
    auto derived = pipe::labels(labels, placement, nullptr, label_limits);
    limits.checkpoint();
    return {origin, std::move(image), placement, std::move(derived)};
}

} // namespace didpix::apps::cleaner
