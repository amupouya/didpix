#include "driver.hpp"
#include <algorithm>
#include <didpix/img/prep.hpp>
#include <didpix/img/warp.hpp>
#include <didpix/media/image.hpp>
#include <didpix/media/tiff.hpp>

namespace comparison {
namespace {
using namespace didpix;
constexpr size_t side = 416, frame = 3 * side * side;

std::vector<media::Bytes> encoded(const Path &dir) {
    std::vector<media::Bytes> result;
    for (size_t i = 0; i < 64 && std::filesystem::exists(dir / (std::to_string(i) + ".png")); ++i) {
        result.push_back(load<std::byte>(dir / (std::to_string(i) + ".png")));
    }
    if (result.empty()) {
        throw std::invalid_argument("No images supplied");
    }
    return result;
}

void decode(const Path &input, const Path &output, bool pipeline) {
    const auto sources = encoded(input);
    std::vector<std::byte> rgb(sources.size() * frame);
    std::vector<float> packed(pipeline ? rgb.size() : 0);
    std::vector<img::View> views;
    std::vector<img::Writable> targets;
    for (size_t i = 0; i < sources.size(); ++i) {
        tensor::Writable data(std::span<std::byte>(rgb).subspan(i * frame, frame),
                              tensor::DType::u8, tensor::Layout({side, side, 3}));
        targets.emplace_back(data, img::Format::rgb);
        views.push_back(targets.back().read());
    }
    const auto unpack = [&] {
        for (size_t i = 0; i < sources.size(); ++i) {
            const auto im = media::decode_image(io::Reader(sources[i]));
            if (im.info.color != img::Format::rgb || im.info.type != tensor::DType::u8 ||
                im.info.width != side || im.info.height != side) {
                throw std::invalid_argument("Expected 416 RGB");
            }
            if (pipeline) {
                img::flip(im.view(), targets[i], true, false);
            } else {
                std::ranges::copy(im.pixels.read().flat(), rgb.begin() + i * frame);
            }
        }
    };
    if (!pipeline) {
        serve(output, [&] {
            unpack();
            return std::span(rgb);
        });
        return;
    }
    const tensor::Writable dst(std::as_writable_bytes(std::span(packed)), tensor::DType::f32,
                               tensor::Layout({sources.size(), 3, side, side}));
    constexpr img::Channel order[]{{0, 1.f / 255}, {1, 1.f / 255}, {2, 1.f / 255}};
    serve(output, [&] {
        unpack();
        img::prepare(views, dst, img::Axes::chw, order);
        return std::span(packed);
    });
}

void transform(const Path &input, const Path &output, bool flip) {
    const auto pixels = load<std::byte>(input);
    if (pixels.size() % frame) {
        throw std::invalid_argument("Partial frame");
    }
    std::vector<img::View> views;
    for (size_t i = 0; i < pixels.size(); i += frame) {
        views.emplace_back(tensor::View(std::span(pixels).subspan(i, frame), tensor::DType::u8,
                                        tensor::Layout({side, side, 3})),
                           img::Format::bgr);
    }
    if (flip) {
        std::vector<std::byte> flipped(pixels.size());
        std::vector<img::Writable> targets;
        for (size_t i = 0; i < flipped.size(); i += frame) {
            targets.emplace_back(tensor::Writable(std::span(flipped).subspan(i, frame),
                                                  tensor::DType::u8,
                                                  tensor::Layout({side, side, 3})),
                                 img::Format::bgr);
        }
        serve(output, [&] {
            for (size_t i = 0; i < views.size(); ++i) {
                img::flip(views[i], targets[i], true, false);
            }
            return std::span(flipped);
        });
        return;
    }
    std::vector<float> values(pixels.size());
    const tensor::Writable dst(std::as_writable_bytes(std::span(values)), tensor::DType::f32,
                               tensor::Layout({views.size(), 3, side, side}));
    constexpr img::Channel order[]{{2, 1.f / 255}, {1, 1.f / 255}, {0, 1.f / 255}};
    serve(output, [&] {
        img::prepare(views, dst, img::Axes::chw, order);
        return std::span(values);
    });
}
} // namespace

void images(std::string_view task, const Path &input, const Path &output) {
    if (task == "tiff") {
        const auto data = load<std::byte>(input);
        serve(output, [&] {
            media::Tiff t{io::Reader(data)};
            auto p = t.page(0);
            return t.read(0, {0, 0, p.width, p.height}, 1 << 24).pixels;
        });
    } else if (task == "png" || task == "pipeline") {
        decode(input, output, task == "pipeline");
    } else if (task == "flip" || task == "pack") {
        transform(input, output, task == "flip");
    } else {
        throw std::invalid_argument("Unknown task");
    }
}
} // namespace comparison
