#include <didpix/predict/sam.hpp>
#include <didpix/img/warp.hpp>
#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>

namespace didpix::predict {
namespace {
using tensor::DType;
constexpr auto f32 = DType::f32;
constexpr size_t side = 1024, cells = side * side, low = 256 * 256;
const tensor::Shape feature{1, 256, 64, 64};
const tensor::Shape pair_shape{2, 256, 64, 64};

void require(bool ok, const char *reason) {
    if (!ok) {
        throw std::invalid_argument(reason);
    }
}

void budget(bool ok, const model::Limits &limits) {
    if (limits.stop.stop_requested()) {
        throw std::runtime_error("SAM cancelled");
    }
    if (!ok) {
        throw std::length_error("SAM workspace or output limit");
    }
}

template <class T>
tensor::Writable view(std::vector<T> &data, tensor::Shape shape, DType type = f32) {
    return {std::as_writable_bytes(std::span(data)), type, tensor::Layout(std::move(shape))};
}

void check_ports(const model::Signature &sig, bool encoder) {
    model::Symbols symbols;
    auto input = [&](const char *name, tensor::Shape shape, DType type = f32) {
        model::match(sig.inputs()[sig.input(name)], type, shape, symbols);
    };
    auto output = [&](const char *name, tensor::Shape shape) {
        model::match(sig.outputs()[sig.output(name)], f32, shape, symbols);
    };
    require(sig.inputs().size() == (encoder ? 1 : 4) && sig.outputs().size() == 2,
            "Unexpected SAM ports");
    if (encoder) {
        input("pixel_values", {1, 3, side, side});
        output("image_embeddings", feature);
        output("image_positional_embeddings", feature);
    } else {
        input("image_embeddings", feature);
        input("image_positional_embeddings", feature);
        input("input_points", {1, 1, 1, 2});
        input("input_labels", {1, 1, 1}, DType::i64);
        output("iou_scores", {1, 1, 3});
        output("pred_masks", {1, 1, 3, 256, 256});
    }
}

// Pack directly into a zero-initialized CHW canvas so padding stays zero after normalization.
std::vector<float> prepare(img::View image, geo::Extent2 scaled, std::stop_token stop) {
    size_t w = scaled.width, h = scaled.height;
    std::vector<uint8_t> rgb(h * w * 3);
    img::resize(image, {view(rgb, {h, w, 3}, DType::u8), img::Format::rgb});
    std::vector<float> canvas(3 * cells);
    constexpr float mean[] = {.485f, .456f, .406f}, sd[] = {.229f, .224f, .225f};
    for (size_t y = 0; y < h; ++y) {
        if (stop.stop_requested()) {
            throw std::runtime_error("SAM cancelled");
        }
        for (size_t x = 0; x < w; ++x) {
            for (size_t c = 0; c < 3; ++c) {
                canvas[c * cells + y * side + x] =
                    (rgb[(y * w + x) * 3 + c] / 255.f - mean[c]) / sd[c];
            }
        }
    }
    return canvas;
}

template <class Byte>
auto halves(std::span<Byte> bytes) {
    using V = tensor::BasicView<Byte>;
    return std::array{V{bytes.first(Sam::cache_bytes / 2), f32, tensor::Layout(feature)},
                      V{bytes.last(Sam::cache_bytes / 2), f32, tensor::Layout(feature)}};
}

mask::Runs restore(std::span<float> logits, SamSize size, Cut cut, const model::Limits &limits) {
    auto [w, h] = size.source;
    std::vector<float> canvas(cells), pixels(size_t(w) * h);
    img::Writable full{view(canvas, {side, side}), img::Format::gray};
    tensor::View raw{std::as_bytes(logits), f32, tensor::Layout({256, 256})};
    img::resize({raw, img::Format::gray}, full);
    const auto roi = full.read().roi(0, 0, size.resized.width, size.resized.height);
    img::resize(roi, {view(pixels, {h, w}), img::Format::gray});
    return segment(pixels, {w, h}, cut, limits.stop);
}
} // namespace

SamSize sam_size(geo::Extent2 source) {
    auto [w, h] = source;
    require(w && h && uint64_t(w) * h <= INT_MAX, "Invalid SAM image size");
    const auto longest = std::max(w, h);
    auto scale = [&](uint32_t n) { return uint32_t((uint64_t(n) * side + longest / 2) / longest); };
    geo::Extent2 scaled{scale(w), scale(h)};
    require(scaled.width && scaled.height, "SAM resize would remove an axis");
    return {source, scaled};
}

SamPoints sam_points(geo::Extent2 source, std::span<const Click> clicks) {
    const auto scaled = sam_size(source).resized;
    require(!clicks.empty() && clicks.size() <= 256, "Expected 1 to 256 SAM clicks");
    SamPoints result;
    result.xy.reserve(clicks.size() * 2);
    result.labels.reserve(clicks.size());
    for (const auto &[point, positive] : clicks) {
        require(point.x >= 0 && point.x < source.width && point.y >= 0 && point.y < source.height,
                "Outside SAM image");
        result.xy.push_back(float(point.x * scaled.width / source.width));
        result.xy.push_back(float(point.y * scaled.height / source.height));
        result.labels.push_back(positive ? 1 : 0);
    }
    return result;
}

Sam::Sam(model::Session &encoder, model::Session &decoder) : encoder_(encoder), decoder_(decoder) {
    require(encoder.identity().device == decoder.identity().device &&
                encoder.identity().files.empty() && decoder.identity().files.empty(),
            "Incompatible SAM sessions");
    check_ports(encoder.signature(), true);
    check_ports(decoder.signature(), false);
}

std::string Sam::digest() const {
    return encoder_.identity().digest + "/" + decoder_.identity().digest;
}

const std::string &Sam::device() const {
    return encoder_.identity().device;
}

Key Sam::key(pipe::Origin origin, geo::Extent2 source) const {
    (void)sam_size(source);
    return {origin, encoder_.identity().digest,
            "slimsam-rgb-v1/" + std::to_string(source.width) + "x" + std::to_string(source.height)};
}

void Sam::encode(img::View image, Embedding &features, const Key &k, model::Limits limits) const {
    geo::Extent2 size{uint32_t(image.cols()), uint32_t(image.rows())};
    require(image.format() == img::Format::rgb && image.dtype() == DType::u8 &&
                k == key(k.image, size),
            "Expected matching RGB8 SAM source");
    budget(limits.inputs >= 3 * cells * (sizeof(float) + 1) && limits.outputs >= cache_bytes,
           limits);
    auto data = prepare(image, sam_size(size).resized, limits.stop);
    auto pair = std::make_shared<tensor::Tensor>(f32, pair_shape, cache_bytes);
    auto slots = halves(pair->write().flat());
    model::Input inputs[] = {{"pixel_values", view(data, {1, 3, side, side}).read()}};
    model::Output outputs[] = {{"image_embeddings", {}, slots[0]},
                               {"image_positional_embeddings", {}, slots[1]}};
    (void)model::run(encoder_, inputs, outputs, limits);
    features.replace(k, std::move(pair));
}

mask::Runs Sam::refine(const Embedding &features, const Key &k, geo::Extent2 source,
                       std::span<const Click> clicks, Cut cut, model::Limits limits) const {
    auto pair = features.lookup(k);
    require(k == key(k.image, source) && pair, "Mismatched SAM key");
    const auto cached = pair->read();
    require(cached.layout().shape() == pair_shape && cached.dtype() == f32,
            "Mismatched SAM embedding");
    require(cut.activation == Activation::sigmoid && cut.threshold >= 0 && cut.threshold <= 1,
            "Invalid SAM mask threshold");
    auto prompt = sam_points(source, clicks);
    const auto count = clicks.size();
    budget(limits.inputs >= cache_bytes + count * 16 &&
               limits.outputs >= (3 * low + 3) * sizeof(float) &&
               limits.inputs / sizeof(float) >=
                   cells + size_t(source.width) * source.height + 3 * low,
           limits);
    const auto slots = halves(pair->read().flat());
    model::Input inputs[] = {
        {"input_points", view(prompt.xy, {1, 1, count, 2}).read()},
        {"input_labels", view(prompt.labels, {1, 1, count}, DType::i64).read()},
        {"image_embeddings", slots[0]},
        {"image_positional_embeddings", slots[1]}};
    std::vector<float> scores(3), masks(3 * low);
    model::Output outputs[] = {{"iou_scores", {}, view(scores, {1, 1, 3})},
                               {"pred_masks", {}, view(masks, {1, 1, 3, 256, 256})}};
    (void)model::run(decoder_, inputs, outputs, limits);
    require(std::ranges::all_of(scores, [](float x) { return std::isfinite(x); }),
            "Nonfinite SAM quality");
    auto best = std::max_element(scores.begin(), scores.end()) - scores.begin();
    return restore(std::span(masks).subspan(best * low, low), sam_size(source), cut, limits);
}
} // namespace didpix::predict
