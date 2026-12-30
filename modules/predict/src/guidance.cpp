#include <didpix/predict/local.hpp>

#include <cmath>
#include <stdexcept>

namespace didpix::predict {
namespace {
/// Box support uses half-open image edges sampled at pixel centres.
uint32_t edge(double coordinate) {
    return uint32_t(std::ceil(coordinate - .5));
}

void rasterize(const Guidance &g, uint32_t width, uint32_t height, std::span<float> out,
               std::stop_token stop) {
    auto cell = [&](size_t x, size_t y, size_t plane) -> float & {
        return out[4 * (y * width + x) + plane];
    };
    for (auto click : g.clicks) {
        const auto [x, y] = click.point;
        if (!(x >= 0 && y >= 0 && x < width && y < height)) {
            throw std::invalid_argument("Click outside feature grid");
        }
        cell(size_t(x), size_t(y), click.positive ? 0 : 1) = 1;
    }
    if (g.box) {
        const auto b = *g.box;
        for (auto y = edge(b.y1); y < edge(b.y2); ++y) {
            tensor::checkpoint(stop);
            for (auto x = edge(b.x1); x < edge(b.x2); ++x) {
                cell(x, y, 2) = 1;
            }
        }
    }
    if (g.source_mask) {
        for (auto run : g.source_mask->spans()) {
            tensor::checkpoint(stop);
            for (auto x = run.x0; x < run.x1; ++x) {
                cell(x, run.y, 3) = 1;
            }
        }
    }
}
} // namespace

std::vector<mask::Runs> Local::refine(const Embedding &cache, const Key &key, const Prompt &prompt,
                                      Cut cut, LocalLimits limits) const {
    check(Task::decoder, limits);
    (void)probability(cut.threshold, Activation::probability);
    (void)probability(0, cut.activation);
    if (key.encoder != spec_.features->encoder || key.profile != spec_.features->profile) {
        throw std::invalid_argument("Decoder and encoder profiles disagree");
    }
    const auto features = cache.lookup(key);
    if (!features) {
        throw std::invalid_argument("No matching image encoding");
    }
    const auto input = features->read();
    if (input.layout().shape() != spec_.input.shape || input.dtype() != tensor::DType::f32) {
        throw std::invalid_argument("Missing or incompatible feature grid");
    }
    const auto &shape = spec_.auxiliary->shape;
    const auto width = uint32_t(shape[2]), height = uint32_t(shape[1]);
    const pipe::Path path(key.image, {width, height}, {});
    const auto guidance = guide(prompt, path, {true, true, false, true});
    tensor::Layout layout(shape);
    std::vector<float> values(layout.size());
    rasterize(guidance, width, height, values, limits.io.stop);
    tensor::View planes(std::as_bytes(std::span(values)), tensor::DType::f32, layout);
    return masks(input, planes, cut, limits);
}
} // namespace didpix::predict
