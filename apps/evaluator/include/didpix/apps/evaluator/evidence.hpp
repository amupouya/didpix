#pragma once

/// @file
/// @brief Own saved detections and replace just one side of a controlled experiment.

#include <didpix/apps/evaluator/protocol.hpp>
#include <didpix/eval/segment.hpp>
#include <memory>
#include <variant>

namespace didpix::apps::evaluator {

using Region = std::variant<geo::XYXY, geo::OBB, geo::Polys, mask::Runs, eval::Solid>;

struct Object {
    data::Ref sample;
    eval::Id id, label;
    Region region;
    /// Optional size for slicing. Use pixel area for image regions, cells for
    /// masks, squared frame units for bird-eye and cubic units for volume.
    std::optional<double> size = {};
};

struct Prediction {
    Object object;
    double score;
};

struct Reference {
    Object object;
    eval::Use use = eval::Use::regular;
};

/// Coverage includes every processed sample, even those producing zero rows.
/// A model version identifies the complete run, including preprocessing.
struct Predictions {
    data::Version version;
    std::vector<data::Ref> coverage;
    std::vector<Prediction> rows;
    bool complete_scores = true;
};

struct Labels {
    data::Version version;
    std::vector<data::Ref> coverage;
    std::vector<Reference> rows;
};

/// Immutable shared storage. Copies retain ownership without copying regions.
/// Replacing a side creates a new run and preserves the other side by identity.
class Evidence {
public:
    Evidence(Roster roster, Protocol protocol, Predictions predictions, Labels labels,
             data::Limits limits = {});
    [[nodiscard]] Evidence relabel(Labels labels, data::Limits limits = {}) const;
    [[nodiscard]] Evidence repredict(Predictions predictions, data::Limits limits = {}) const;
    [[nodiscard]] const Roster &roster() const & noexcept;
    const Roster &roster() const && = delete;
    [[nodiscard]] const Protocol &protocol() const & noexcept;
    const Protocol &protocol() const && = delete;
    [[nodiscard]] const Predictions &model() const & noexcept;
    const Predictions &model() const && = delete;
    [[nodiscard]] const Labels &labels() const & noexcept;
    const Labels &labels() const && = delete;
    [[nodiscard]] std::span<const eval::Prediction> predictions() const & noexcept;
    std::span<const eval::Prediction> predictions() const && = delete;
    [[nodiscard]] std::span<const eval::Truth> references() const & noexcept;
    std::span<const eval::Truth> references() const && = delete;
    /// Evaluate only requested candidate pairs. Indices refer to original storage.
    [[nodiscard]] double similarity(size_t prediction, size_t reference,
                                    std::stop_token stop = {}) const;

private:
    struct Context;
    struct Model;
    struct Truth;
    std::shared_ptr<const Context> context_;
    std::shared_ptr<const Model> model_;
    std::shared_ptr<const Truth> truth_;
};

} // namespace didpix::apps::evaluator
