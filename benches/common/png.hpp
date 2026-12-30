#pragma once

#include "scratch.hpp"
#include <didpix/media/image.hpp>

namespace didpix::bench {

/// Keep the same encoded bytes for both storage modes. Opening the file and
/// preparing seeded pixels stay outside the measured operation.
class Png {
public:
    explicit Png(unsigned side) {
        media::Image image{{side, side, img::Format::gray, img::DType::u8},
                           {img::DType::u8, {side, side}, size_t(side) * side}};
        std::mt19937 random(7);
        for (auto &byte : image.pixels.write().flat()) {
            byte = std::byte(random() & 255);
        }
        bytes_ = media::encode_image(image.view());
        scratch_.write(bytes_);
        file_.emplace(scratch_.path());
    }

    io::Reader reader(bool file) const { return file ? io::Reader(*file_) : io::Reader(bytes_); }

private:
    media::Bytes bytes_;
    Scratch scratch_;
    std::optional<io::File> file_;
};
} // namespace didpix::bench
