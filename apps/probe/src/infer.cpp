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

// Different mode names can produce exactly the same sampling grid. Store
// only the six fits per distinct grid, never a cache of full-size images.
struct Trial {
    geo::Extent2 size;
    img::Sample kernel;
    std::vector<Fit> fits;
};

std::span<const Fit> evaluate(std::vector<Trial> &trials, img::View source,
                              const tensor::View &observed, const Geometry &g, img::Sample kernel,
                              const Search &options) {
    auto size = g.resized;
    bool unscaled = size.width == g.source.width && size.height == g.source.height;
    for (const auto &trial : trials) {
        if (size.width == trial.size.width && size.height == trial.size.height &&
            (unscaled || kernel == trial.kernel)) {
            return trial.fits;
        }
    }
    Region area{0, 0, g.output.width, g.output.height};
    auto &trial = trials.emplace_back(Trial{size, kernel, {}});
    if (unscaled && g.x <= 0 && g.y <= 0 && g.output.width <= size.width &&
        g.output.height <= size.height) {
        auto roi = source.roi(-g.x, -g.y, g.output.width, g.output.height);
        trial.fits = fit(roi, observed, area, options.stop);
    } else {
        if (g.mode == Mode::letterbox) {
            area = {size_t(g.x), size_t(g.y), size.width, size.height};
        }
        auto pixels = render(source, g.output, g.mode, kernel, options.bytes, options.stop);
        trial.fits = fit({pixels.read(), img::Format::rgb}, observed, area, options.stop);
    }
    return trial.fits;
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
        if (item >= layout.batch) {
            throw std::out_of_range("Unknown batch item");
        }
        if (layout.channels == 1) {
            result.next = Next::color;
        }
        if (layout.channels != 3) {
            continue;
        }
        supported = true;
        if (layout.width > INT_MAX / 3 || layout.height > INT_MAX) {
            throw std::length_error("Capture dimensions");
        }
        auto v = image(c, layout.axes, item);
        geo::Extent2 out{unsigned(layout.width), unsigned(layout.height)};
        std::vector<Trial> trials;
        for (auto mode : {Mode::stretch, Mode::letterbox, Mode::center}) {
            auto g = geometry({unsigned(source.cols()), unsigned(source.rows())}, out, mode);
            for (auto kernel : options.kernels) {
                auto fits = evaluate(trials, source, v, g, kernel, options);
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
