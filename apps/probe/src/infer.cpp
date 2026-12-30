#include <didpix/apps/probe/infer.hpp>
#include <algorithm>
#include <climits>
#include <cmath>

namespace didpix::apps::probe {

namespace {
Next follow_up(const Inference &result) {
    if (!result.plausible) {
        return result.ranked.empty() ? Next::contrast : Next::unsupported;
    }
    if (result.plausible == 1) {
        return Next::none;
    }
    const auto &best = result.ranked.front();
    bool axes = false, geometry = false;
    for (size_t i = 1; i < result.plausible; ++i) {
        auto &other = result.ranked[i];
        if (other.transform.order != best.transform.order) {
            return Next::color;
        }
        axes |= other.layout.axes != best.layout.axes;
        geometry |= other.geometry.mode != best.geometry.mode;
    }
    return axes ? Next::axes : geometry ? Next::aspect : Next::detail;
}
} // namespace

Inference infer(img::View source, Capture c, size_t item, const Search &options) {
    tensor::checkpoint(options.stop);
    if (!std::isfinite(options.max_error) || options.max_error < 0 || options.max_error >= 1 ||
        options.kernels.empty() || options.kernels.size() > 5 ||
        source.format() != img::Format::rgb || source.dtype() != tensor::DType::u8) {
        throw std::invalid_argument("Invalid hypothesis search");
    }
    std::array<bool, 5> tested{};
    for (auto k : options.kernels) {
        if (size_t(k) >= tested.size() || tested[size_t(k)]) {
            throw std::invalid_argument("Invalid or repeated sampling method");
        }
        tested[size_t(k)] = true;
    }
    Inference result;
    bool supported = false;
    for (auto layout : layouts(c)) {
        if (layout.channels != 3) {
            continue;
        }
        supported = true;
        if (layout.width > INT_MAX / 3 || layout.height > INT_MAX) {
            throw std::length_error("Capture dimensions");
        }
        auto v = image(c, layout.axes, item);
        geo::Extent2 out{unsigned(layout.width), unsigned(layout.height)};
        for (auto mode : {Mode::stretch, Mode::letterbox, Mode::center}) {
            auto g = geometry({unsigned(source.cols()), unsigned(source.rows())}, out, mode);
            Region area{0, 0, out.width, out.height};
            if (mode == Mode::letterbox) {
                area = {size_t(g.x), size_t(g.y), g.resized.width, g.resized.height};
            }
            for (auto kernel : options.kernels) {
                auto pixels = render(source, out, mode, kernel, options.bytes, options.stop);
                auto fits = fit({pixels.read(), img::Format::rgb}, v, area, options.stop);
                for (auto &f : fits) {
                    result.plausible += f.error <= options.max_error;
                    result.ranked.push_back({layout, c.values.dtype(), g, kernel, f});
                }
            }
        }
    }
    std::ranges::stable_sort(result.ranked, {},
                             [](const Candidate &c) { return c.transform.error; });
    if (supported) {
        result.next = follow_up(result);
    }
    return result;
}

} // namespace didpix::apps::probe
