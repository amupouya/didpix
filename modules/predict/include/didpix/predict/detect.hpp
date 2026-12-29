#pragma once

/// @file
/// @brief Explicit decoded detection heads with class vectors or final score and class pairs.

#include <didpix/predict/classify.hpp>
#include <didpix/geo/obb.hpp>

#include <variant>

namespace didpix::predict {
enum class Format { xyxy, xywh, cxcywh, rotated };

/// Four coordinates, optional angle in radians, then scores. In final
/// mode the last two fields are probability and integer channel index.
struct Head {
    Format format;
    bool final = false;
    std::optional<Activation> objectness = {};
    std::optional<geo::Size2> normalized_to = {};
    size_t top = 1;
};

using Box = std::variant<geo::XYXY, geo::OBB>;

struct Detection {
    size_t row;
    Box box;
    Score score;
};

/// Decode one image. Coordinates are never silently clipped or rounded.
[[nodiscard]] std::vector<Detection> detect(Matrix rows, const Head &head, const Classes &classes,
                                            size_t limit = 1u << 20, std::stop_token stop = {});
} // namespace didpix::predict
