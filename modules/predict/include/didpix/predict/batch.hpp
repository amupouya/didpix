#pragma once

/// @file
/// @brief Interpret a named, typed model output across an aligned image batch.

#include <didpix/predict/contract.hpp>
#include <didpix/predict/detect.hpp>
#include <didpix/model/run.hpp>

namespace didpix::predict {
/// One host result in [batch,rows,fields] or [batch,fields,rows] order.
/// Both name and semantic role must agree with the session contract.
struct Detector {
    std::string name, role;
    Head head;
    bool transposed = false;
    size_t max_detections = 1u << 20, max_scratch_bytes = 1u << 28;
};

struct Image {
    uint64_t id;
    std::vector<Detection> detections;
};

/// Consume a model::batch delivery. Compact float32 storage is read in place
/// even at unaligned byte offsets. Other numeric types use a single bounded conversion buffer.
[[nodiscard]] std::vector<Image> decode(const model::Result &result, std::span<const uint64_t> ids,
                                        const Detector &detector, const Classes &classes,
                                        std::optional<tensor::Quant> quant = {},
                                        std::stop_token stop = {});
} // namespace didpix::predict
