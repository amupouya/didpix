#pragma once

/// @file
/// @brief Versioned prompt preparation and bounded reuse of image embeddings.

#include <didpix/pipe/map.hpp>
#include <didpix/mask/runs.hpp>
#include <didpix/tensor/view.hpp>

#include <memory>
#include <string>

namespace didpix::predict {
struct Click {
    geo::Point2 point;
    bool positive;
};

/// Input masks live in source space. Keep them sparse with their mapping.
struct Prompt {
    std::vector<Click> clicks;
    std::optional<geo::XYXY> box = {};
    std::string text = {};
    std::shared_ptr<const mask::Runs> mask = {};
};

struct Guidance {
    pipe::Origin image;
    std::vector<Click> clicks;
    std::optional<geo::XYXY> box;
    std::string text;
    std::shared_ptr<const mask::Runs> source_mask;
};

/// Map clicks and boxes to model edges. Reject unsupported prompts,
/// clipped boxes and non-axis-preserving projections rather than guessing.
struct Supports {
    bool clicks = false, box = false, text = false, mask = false;
    size_t max_clicks = 256, max_text_bytes = 4096;
};

[[nodiscard]] Guidance guide(const Prompt &prompt, const pipe::Path &path, Supports supports);

/// Prompt generation is deliberately absent. New clicks reuse the same
/// encoder result until image revision, encoder or preprocessing changes.
struct Key {
    pipe::Origin image;
    std::string encoder, profile;
    bool operator==(const Key &) const = default;
};

class Embedding {
public:
    explicit Embedding(size_t max_bytes) : limit_(max_bytes) {}

    void replace(Key key, std::shared_ptr<const tensor::Tensor> data);
    [[nodiscard]] std::shared_ptr<const tensor::Tensor> lookup(const Key &key) const;

private:
    size_t limit_;
    Key key_{};
    std::shared_ptr<const tensor::Tensor> data_;
};
} // namespace didpix::predict
