#pragma once

/// @file
/// @brief Rank compatible preprocessing paths and recommend a discriminating follow-up input.

#include <didpix/apps/probe/affine.hpp>
#include <didpix/apps/probe/geometry.hpp>
#include <didpix/apps/probe/layout.hpp>

namespace didpix::apps::probe {

enum class Next { none, color, aspect, detail, contrast, axes, unsupported };

struct Candidate {
    Layout layout;
    tensor::DType dtype;
    Geometry geometry;
    img::Sample kernel;
    Fit transform;
};

struct Search {
    double max_error = 1e-4;
    /// Workspace limits apply per geometry, including the center-crop intermediate.
    size_t bytes = 128u << 20;
    std::vector<img::Sample> kernels{img::Sample::linear, img::Sample::nearest};
    std::stop_token stop = {};
};

struct Inference {
    /// Ordered best first. Only the first plausible entries meet the acceptance bound.
    std::vector<Candidate> ranked;
    size_t plausible = 0;
    Next next = Next::unsupported;

    [[nodiscard]] const Candidate *unique() const & noexcept {
        return plausible == 1 && !ranked.empty() ? &ranked.front() : nullptr;
    }

    const Candidate *unique() const && = delete;
};

/// Compare a known RGB8 target against one pre-inference sample. Three-channel
/// hypotheses are conditional on the supplied sampling methods and residual limit.
[[nodiscard]] Inference infer(img::View source, Capture actual, size_t item = 0,
                              const Search &options = {});

} // namespace didpix::apps::probe
