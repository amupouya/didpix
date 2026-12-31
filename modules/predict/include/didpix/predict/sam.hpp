#pragma once
/// @file Prepared two-session SlimSAM inference for a single RGB image and sparse clicks.
#include <didpix/img/view.hpp>
#include <didpix/model/run.hpp>
#include <didpix/predict/prompt.hpp>
#include <didpix/predict/segment.hpp>

namespace didpix::predict {
/// Source and rounded, unpadded image extents. Padding is on the bottom and right.
struct SamSize {
    geo::Extent2 source, resized;
};

[[nodiscard]] SamSize sam_size(geo::Extent2 source);

/// Clicks are in source coordinates. Background clicks remain distinct from padding.
struct SamPoints {
    std::vector<float> xy;
    std::vector<int64_t> labels;
};

[[nodiscard]] SamPoints sam_points(geo::Extent2 source, std::span<const Click> clicks);

/// Borrow the original FP32 SlimSAM sessions. Neither session is compiled during a request.
/// This adapter expects embedded weights and the named Hugging Face ONNX ports.
class Sam {
public:
    Sam(model::Session &encoder, model::Session &decoder);
    static constexpr size_t cache_bytes = 2 * 256 * 64 * 64 * sizeof(float);
    [[nodiscard]] std::string digest() const;
    [[nodiscard]] const std::string &device() const;
    [[nodiscard]] Key key(pipe::Origin origin, geo::Extent2 source) const;
    void encode(img::View source, Embedding &features, const Key &key,
                model::Limits limits = {}) const;
    /// Select by predicted IoU, upsample logits, remove padding, then threshold at source
    /// resolution.
    [[nodiscard]] mask::Runs refine(const Embedding &features, const Key &key, geo::Extent2 source,
                                    std::span<const Click> clicks, Cut cut,
                                    model::Limits limits = {}) const;

private:
    model::Session &encoder_, &decoder_;
};
} // namespace didpix::predict
