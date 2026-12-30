#pragma once

/// @file
/// @brief Run aligned detector batches or open retained source-coordinate predictions.

#include <didpix/apps/inference/source.hpp>
#include <didpix/apps/inference/timing.hpp>
#include <memory>

namespace didpix::apps::inference {

struct Job {
    Key key;
    img::View pixels;
    uint64_t tile = 0;
    std::optional<predict::Window> crop = {};
};

/// One dispatch owns one set of timings, including when several frames share it.
struct Batch {
    std::shared_ptr<const predict::Profile> profile;
    std::vector<Key> keys;
    std::vector<predict::Prediction> predictions;
    Timing stages;
    std::optional<predict::Trace> trace = {};
};

/// The sink may take ownership. Return the number delivered before a stop
/// between batches. A failed dispatch never emits an incomplete batch.
using Delivery = std::function<void(Batch &&)>;
[[nodiscard]] size_t run(const predict::Worker &worker, std::span<const Job> jobs,
                         const Delivery &deliver, predict::Budget budget = {},
                         std::stop_token stop = {});

/// Rebuild the class lookup from the supplied schema and recorded recipe.
/// Saved batches never start a model or invent stage durations.
[[nodiscard]] Batch restore(predict::Profile profile, const ann::Schema &schema,
                            std::vector<Key> keys, std::vector<predict::Prediction> results,
                            Timing stages = {}, size_t limit = 1u << 20, std::stop_token stop = {});

} // namespace didpix::apps::inference
