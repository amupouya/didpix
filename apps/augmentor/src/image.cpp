#include <didpix/apps/augmentor/image.hpp>

#include <algorithm>
#include <climits>

namespace didpix::apps::augmentor {

Source Original::source() const noexcept {
    return {ref, pixels.cols(), pixels.rows(), pixels.format(), pixels.dtype()};
}

namespace {
void advance(Source &frame, const Step &step) {
    if (auto w = std::get_if<Warp>(&step.operation)) {
        frame.width = w->width;
        frame.height = w->height;
    } else if (auto target = std::get<Effect>(step.operation).target) {
        frame.format = *target;
    }
}

size_t bytes(Source s, size_t limit) {
    auto pixel = size_t(img::channels(s.format)) * tensor::width(s.dtype);
    if (size_t(s.width) > INT_MAX / pixel || size_t(s.width) > limit / pixel / s.height) {
        throw std::length_error("Image exceeds workspace");
    }
    return size_t(s.width) * s.height * pixel;
}

void check(std::stop_token stop) {
    if (stop.stop_requested()) {
        throw data::Cancelled();
    }
}
} // namespace

Image Workspace::render(const Replay &replay, Original input, std::stop_token stop) & {
    check(stop);
    auto source = input.source();
    if (replay.sample().source() != source) {
        throw std::invalid_argument("Wrong original for augmentation");
    }
    std::array<size_t, 2> required{};
    size_t i = 0;
    auto spec = source;
    for (auto &step : replay.steps()) {
        advance(spec, step);
        auto &n = required[i++ % 2];
        n = std::max(n, bytes(spec, limit_));
    }
    if (required[0] > limit_ - required[1]) {
        throw std::length_error("Live augmentation buffers exceed limit");
    }
    auto pixels = input.pixels.bytes();
    std::less<const std::byte *> less;
    for (auto &b : buffers_) {
        if (!b.empty() && less(pixels.data(), b.data() + b.size()) &&
            less(b.data(), pixels.data() + pixels.size())) {
            throw std::invalid_argument("Expected original pixels outside workspace");
        }
    }
    // Release old capacities before growing the opposite slot on a shape change.
    if (std::max(required[0], buffers_[0].capacity()) >
        limit_ - std::max(required[1], buffers_[1].capacity())) {
        for (auto &b : buffers_) {
            std::vector<std::byte>().swap(b);
        }
    }
    for (size_t j = 0; j < 2; ++j) {
        if (buffers_[j].size() < required[j]) {
            std::vector<std::byte>().swap(buffers_[j]);
            buffers_[j] = std::vector<std::byte>(required[j]);
        }
    }
    Image out{source, replay.sample().recipe().version(), replay.sample().seed(), input.pixels, {}};
    spec = source;
    i = 0;
    for (auto &step : replay.steps()) {
        check(stop);
        advance(spec, step);
        img::Writable dest({buffers_[i++ % 2], spec.dtype,
                            tensor::Layout({size_t(spec.height), size_t(spec.width),
                                            size_t(img::channels(spec.format))})},
                           spec.format);
        if (auto w = std::get_if<Warp>(&step.operation)) {
            auto where = pipe::transform(out.pixels, dest, w->operation, w->sampling,
                                         pipe::Plane::color, stop);
            auto flip = std::get_if<pipe::Reflect>(&w->operation);
            out.maps.push_back({step.id, std::move(where), flip && flip->horizontal});
        } else {
            (void)pipe::effect(out.pixels, dest, std::get<Effect>(step.operation).operation, stop);
        }
        out.pixels = dest.read();
    }
    check(stop);
    return out;
}

} // namespace didpix::apps::augmentor
