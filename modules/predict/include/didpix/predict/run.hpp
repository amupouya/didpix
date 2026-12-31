#pragma once

/// @file
/// @brief Execute a prepared single-input image detector with explicit output semantics.

#include <didpix/predict/batch.hpp>
#include <didpix/predict/map.hpp>
#include <didpix/pipe/image.hpp>
#include <didpix/tensor/compare.hpp>
#include <atomic>
#include <chrono>

namespace didpix::predict {

/// Stored channels are ranked separately, even if several map to one label.
/// An empty label marks background. Output axes must agree with Detector::transposed.
struct Recipe {
    std::string digest;
    Meaning input, output;
    img::Format format;
    geo::Extent2 size;
    pipe::Packing packing;
    Detector detector;
    std::vector<Channel> channels;
    Activation activation;
    bool letterbox = false;
    pipe::Sampling sampling = {};
    std::optional<pipe::Quantization> encode = {}, decode = {};
    model::Properties files = {};
};

/// Owned interpretation and runtime identity for recording a completed batch.
struct Profile {
    Recipe recipe;
    Classes classes;
    model::Identity runtime;
};

/// Validate an archived interpretation and rebuild its lookup against a pinned schema.
/// A saved profile cannot establish model port types without the original signature.
void validate(Profile &profile, const ann::Schema &schema);

/// The prepared session must outlive this worker. No implicit model loading.
class Worker {
public:
    Worker(model::Session &session, Recipe recipe, const ann::Schema &schema);

    [[nodiscard]] model::Session &session() const noexcept { return session_; }

    [[nodiscard]] const Recipe &recipe() const & noexcept { return recipe_; }

    [[nodiscard]] const Classes &classes() const & noexcept { return classes_; }

    [[nodiscard]] Profile profile() const { return {recipe_, classes_, session_.identity()}; }

private:
    model::Session &session_;
    Recipe recipe_;
    Classes classes_;
};

struct Window {
    int x, y, width, height;
    bool operator==(const Window &) const = default;
};

/// Supply the original view, even for a tile. IDs identify batch items.
struct Request {
    uint64_t id;
    pipe::Origin origin;
    img::View image;
    uint64_t tile = 0;
    std::optional<Window> crop = {};
};

struct Prediction {
    uint64_t id, tile;
    pipe::Path path;
    std::vector<Region> regions;

    /// Compare original frame support independently of model resolution or padding.
    [[nodiscard]] geo::XYXY support() const noexcept;
};

struct Trace {
    tensor::Tensor input, output;
};

using Tolerance = tensor::Tolerance;
using Difference = tensor::Difference;

/// Compare an optional capture at one boundary. Different shapes cannot be broadcast.
[[nodiscard]] Difference difference(const Trace &actual, const Trace &reference, bool output,
                                    Tolerance tolerance = {}, std::stop_token stop = {});

struct Execution {
    std::vector<Prediction> images;
    std::chrono::nanoseconds prepare, execute, decode;
    bool cold;
    std::optional<Trace> trace = {};
};

struct Budget {
    size_t items = 64, workspace = 1u << 28, output = 1u << 28;
    bool capture = false;
};

/// One execution lane. Reuse an exact input allocation across successive
/// batches. The worker, source images and delivered results are never retained.
class Workspace {
    friend Execution run_with(Workspace &, const Worker &, std::span<const Request>, Budget,
                              std::stop_token);
    std::atomic_flag active_{};
    std::optional<tensor::Tensor> pixels_;
};

/// Capture transfers ownership out of the workspace. A failed pack never
/// reaches the model and a subsequent call overwrites the entire input.
[[nodiscard]] Execution run_with(Workspace &workspace, const Worker &worker,
                                 std::span<const Request> batch, Budget budget = {},
                                 std::stop_token stop = {});

/// One synchronous dispatch. The workspace covers the final typed input and
/// at most one reusable resize buffer. Raw capture moves existing storage.
[[nodiscard]] Execution run(const Worker &worker, std::span<const Request> batch,
                            Budget budget = {}, std::stop_token stop = {});
} // namespace didpix::predict
