#include <didpix/apps/cleaner/encode.hpp>
#include <cmath>

namespace didpix::apps::cleaner {

void validate(Output output) {
    const auto &policy = output.codec;
    if (policy.quality < 1 || policy.quality > 100) {
        throw std::invalid_argument("Quality outside 1..100");
    }
    if (policy.format != media::Format::png && policy.format != media::Format::jpeg &&
        policy.format != media::Format::webp) {
        throw media::Unsupported("Expected PNG, JPEG or WebP");
    }
    if ((policy.format == media::Format::jpeg && policy.lossless) ||
        (policy.format == media::Format::png && !policy.lossless)) {
        throw std::invalid_argument("Loss policy incompatible with codec");
    }
    if (policy.lossless == output.min_db.has_value() ||
        (output.min_db && (!std::isfinite(*output.min_db) || *output.min_db <= 0))) {
        throw std::invalid_argument("Set a positive PSNR floor only for lossy output");
    }
    auto profile = media::image_capabilities(policy.format);
    if (!profile.read || !profile.write) {
        throw media::Unsupported("Codec unavailable for verified export");
    }
}

media::Bytes encode(img::View source, Output output, media::Limits limits) {
    validate(output);
    return media::encode_image(source, output.codec, limits);
}

} // namespace didpix::apps::cleaner
