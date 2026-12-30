#pragma once

/// @file
/// @brief Stable transforms, model class mapping and deterministic top-k selection.

#include <didpix/ann/schema.hpp>

namespace didpix::predict {
enum class Activation { probability, sigmoid, softmax };

/// An empty label explicitly excludes a background or unused channel.
struct Channel {
    std::optional<ann::ClassId> label;
    double threshold = 0;
};

struct Score {
    ann::ClassId label;
    double value;
    size_t channel;
};

/// Channels are indexed in model order. Thresholds include equality.
class Classes {
public:
    Classes(const ann::Schema &schema, std::vector<Channel> channels, Activation activation);

    [[nodiscard]] size_t size() const noexcept { return channels_.size(); }

    [[nodiscard]] ann::SchemaVersion version() const noexcept { return version_; }

    [[nodiscard]] std::span<const Channel> channels() const & noexcept { return channels_; }

    std::span<const Channel> channels() const && = delete;

    /// Read one score vector with an explicit element stride. Objectness must
    /// already be a probability. Scratch is reused, sorted by score then channel.
    void rank(std::span<const float> values, std::vector<Score> &scratch, size_t top = 1,
              double objectness = 1, size_t stride = 1) const;
    /// Borrow packed native float bytes without alignment or object lifetime assumptions.
    void rank_bytes(std::span<const std::byte> values, std::vector<Score> &scratch, size_t top,
                    double objectness, size_t stride) const;
    /// Resolve a model class index with a final probability.
    [[nodiscard]] std::optional<Score> resolve(size_t channel, double probability) const;

private:
    ann::SchemaVersion version_;
    std::vector<Channel> channels_;
    Activation activation_;
};

/// Stable for large finite logits. Softmax requires the complete vector.
[[nodiscard]] double probability(double value, Activation activation);
} // namespace didpix::predict
