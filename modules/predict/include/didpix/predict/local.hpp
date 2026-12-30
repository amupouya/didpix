#pragma once

/// @file
/// @brief Explicit local task profiles over a borrowed, already compiled session.

#include <didpix/predict/contract.hpp>
#include <didpix/predict/segment.hpp>
#include <didpix/predict/spatial.hpp>
#include <didpix/predict/prompt.hpp>
#include <didpix/model/run.hpp>
#include <didpix/img/prep.hpp>

namespace didpix::predict {

/// Each profile pins one admissible shape, even for a dynamic model. Prepare another
/// profile on the same session for a different batch or short tail. No model is loaded.
enum class Task {
    classes,
    vocabulary,
    elements,
    planes,
    voxels,
    pose2,
    pose3,
    cuboids,
    encoder,
    decoder
};

struct PortSpec {
    Meaning meaning;
    tensor::Shape shape;
};

struct FeatureSource {
    std::string encoder, profile;
};

struct LocalSpec {
    Task task;
    std::string digest;
    PortSpec input, output;
    std::optional<PortSpec> auxiliary = {};
    model::Properties files = {};
    /// A decoder must declare the compatible encoder and preprocessing identity.
    std::optional<FeatureSource> features = {};
};

/// Normalize same-sized images in output channel order. The caller supplies source-space
/// images or an explicit mapping for crops. No inferred resize, colour swap or metric scale.
struct Pixels {
    std::span<const img::View> images;
    img::Format format;
    std::span<const img::Channel> channels;
};

/// The host supplies embeddings in class order from a compatible text encoder.
/// Rows correspond to terms. The model scores the image against these vectors.
struct Vocabulary {
    std::span<const std::string> terms;
    tensor::View vectors;
};

/// Independently bounded model I/O and decoded records (or sparse runs).
struct LocalLimits {
    model::Limits io = {};
    size_t records = 1u << 22;
};

/// Fixed-shape f32 adapters. Inputs are borrowed synchronously, including original element
/// IDs and optional text features. All returned predictions own their storage.
class Local {
public:
    Local(model::Session &session, LocalSpec spec);

    [[nodiscard]] const LocalSpec &spec() const & noexcept { return spec_; }

    const LocalSpec &spec() const && = delete;

    /// NHWC -> NC. A vocabulary model also requires CF term vectors.
    [[nodiscard]] std::vector<Label> classify(Pixels pixels, std::span<const uint64_t> ids,
                                              const Classes &classes, size_t top = 1,
                                              std::optional<Vocabulary> terms = {},
                                              LocalLimits limits = {}) const;
    /// PF -> PC. The order of points, vertices or faces is supplied by the source.
    [[nodiscard]] std::vector<Label> elements(tensor::View features, std::span<const uint64_t> ids,
                                              const Classes &classes, size_t top = 1,
                                              LocalLimits limits = {}) const;
    /// NHWC -> KHW for one image. Preserve each semantic, instance, depth or panoptic
    /// plane separately. Segment IDs and conflict policy belong to the annotation layer.
    [[nodiscard]] std::vector<mask::Runs> planes(Pixels pixels, Cut cut,
                                                 LocalLimits limits = {}) const;
    /// ZYX -> ZYX. Grid calibration and validity remain with the source.
    [[nodiscard]] mask::Runs voxels(tensor::View grid, Cut cut, LocalLimits limits = {}) const;

    [[nodiscard]] std::vector<Landmark<geo::Point2>> pose2(Pixels pixels,
                                                           const ann::Skeleton &skeleton,
                                                           const pipe::Path &path, double threshold,
                                                           LocalLimits limits = {}) const;
    [[nodiscard]] std::vector<Landmark<geo::Point3>> pose3(tensor::View features,
                                                           const ann::Skeleton &skeleton,
                                                           const geo::Pose &pose, double threshold,
                                                           LocalLimits limits = {}) const;
    [[nodiscard]] std::vector<Volume> cuboids(tensor::View features, const Classes &classes,
                                              const geo::Pose &pose, Anchor anchor,
                                              LocalLimits limits = {}) const;

    /// Encode once for this source and processing key. Reuse across decoder-only changes.
    [[nodiscard]] std::shared_ptr<const tensor::Tensor>
    encode(Pixels pixels, Embedding &cache, const Key &key, LocalLimits limits = {}) const;
    /// Full-resolution feature grid and four NHWC guidance planes in order
    /// positive click, negative click, box interior and prior foreground.
    [[nodiscard]] std::vector<mask::Runs> refine(const Embedding &cache, const Key &key,
                                                 const Prompt &prompt, Cut cut,
                                                 LocalLimits limits = {}) const;

private:
    model::Session &session_;
    LocalSpec spec_;
    size_t input_bytes_, output_bytes_;
    void check(Task expected, const LocalLimits &limits) const;
    [[nodiscard]] tensor::Tensor pack(Pixels pixels, const LocalLimits &limits) const;
    [[nodiscard]] model::Product invoke(tensor::View input, const LocalLimits &limits,
                                        std::optional<tensor::View> extra,
                                        std::optional<tensor::Writable> output) const;
    [[nodiscard]] tensor::Tensor execute(tensor::View input, const LocalLimits &limits,
                                         std::optional<tensor::View> extra = {}) const;
    [[nodiscard]] std::vector<mask::Runs> masks(tensor::View input,
                                                std::optional<tensor::View> extra, Cut cut,
                                                const LocalLimits &limits) const;
};

} // namespace didpix::predict
