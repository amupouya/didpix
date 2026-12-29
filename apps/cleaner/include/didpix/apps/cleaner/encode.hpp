#pragma once

/// @file
/// @brief Create metadata-free image payloads under an explicit codec policy.

#include <didpix/media/image.hpp>
#include <didpix/media/meta.hpp>

namespace didpix::apps::cleaner {

/// Options describe a new stream. No metadata or encoded blocks are copied.
/// A lossy stream requires an explicit positive PSNR floor for verification.
struct Output {
    media::Encoding codec = {};
    std::optional<double> min_db = {};
};

/// Check the requested codec, loss policy and installed read/write profile.
void validate(Output output);
/// Re-encode stored pixels. Apply orientation and any color conversion first.
[[nodiscard]] media::Bytes encode(img::View source, Output output = {}, media::Limits limits = {});

} // namespace didpix::apps::cleaner
