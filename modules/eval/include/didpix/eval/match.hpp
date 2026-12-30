#pragma once

/// @file
/// @brief Score-ordered matching with explicit crowd, tie and exclusion policies.

#include <didpix/eval/metric.hpp>

#include <functional>
#include <vector>
#include <stop_token>

namespace didpix::eval {
struct Key {
    Id sample, object;
    auto operator<=>(const Key &) const = default;
};
enum class Use { regular, ignore, crowd };

struct Truth {
    Key key;
    Id label;
    Use use = Use::regular;
};

struct Prediction {
    Key key;
    Id label;
    double score;
};
enum class Tie { input, identity };

/// Independent limits per sample and class. Every crowd reference can
/// absorb several predictions. An ignored non-crowd object absorbs one.
struct Protocol {
    double overlap = .5, confidence = 0;
    size_t max_detections = 100;
    Tie ties = Tie::input;
    bool class_agnostic = false;
    size_t max_pairs = 1u << 26;
    bool operator==(const Protocol &) const = default;
};
enum class Status { hit, extra, miss, ignored, below, limited };

struct Event {
    Status status;
    std::optional<Prediction> predicted;
    std::optional<Truth> reference;
    std::optional<double> quality;
};

struct Matches {
    Protocol protocol;
    size_t samples = 0, pairs = 0;
    Counts counts;
    /// Predictions in descending confidence order, then unmatched regular
    /// references in source order. Each event owns its evidence.
    std::vector<Event> events;
};

/// Called with prediction and reference indices in the original spans.
/// Provide the declared similarity in [0,1], including any crowd rule.
/// No dense pair matrix is allocated. Every eligible pair counts against
/// max_pairs. Reaching the cap aborts instead of returning partial metrics.
using Similarity = std::function<double(size_t, size_t)>;
[[nodiscard]] Matches match(std::span<const Prediction> predictions,
                            std::span<const Truth> references, const Similarity &quality,
                            Protocol protocol = {}, std::stop_token stop = {});

/// A conservative half-open projection. Disjoint intervals must imply a
/// zero similarity. Coordinates must be finite and begin < end. Projections
/// are requested by original input index and must be deterministic.
struct Interval {
    double begin, end;
};

using IntervalAt = std::function<Interval(size_t)>;

/// As match(), with interval pruning for large groups. The full eligible
/// pair count still applies to max_pairs. At zero overlap even disjoint
/// pairs qualify, so the projections are not needed.
[[nodiscard]] Matches match_intervals(std::span<const Prediction> predictions,
                                      std::span<const Truth> references, const Similarity &quality,
                                      const IntervalAt &predicted, const IntervalAt &expected,
                                      Protocol protocol = {}, std::stop_token stop = {});

/// Deliver one result at a time, reusing the rank order and up to cache_limit
/// pair scores. The similarity must be deterministic and independent of the
/// overlap threshold. Only eligible same-group pairs consume cache slots.
using MatchSink = std::function<void(Matches &&)>;
void sweep(std::span<const Prediction> predictions, std::span<const Truth> references,
           const Similarity &quality, Protocol base, std::span<const double> thresholds,
           const MatchSink &sink, std::stop_token stop = {}, size_t cache_limit = 1u << 20);
} // namespace didpix::eval
