#pragma once
#include <didpix/media/image.hpp>
#include <array>

namespace didpix::apps::inference::test {
/// Two RGB pixels encode one known row for the reshape fixture.
inline img::View pixels() {
    static const media::Image image = [] {
        media::Image item{{2, 1, img::Format::rgb, img::DType::u8}, {img::DType::u8, {1, 2, 3}, 6}};
        auto data = item.pixels.write().flat();
        data[2] = std::byte{2};
        data[3] = data[4] = std::byte{1};
        return item;
    }();
    return image.view();
}
} // namespace didpix::apps::inference::test
