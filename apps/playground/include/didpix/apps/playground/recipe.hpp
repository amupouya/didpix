#pragma once

/// @file
/// @brief Edit a versioned sequence of deterministic image operations.

#include <didpix/data/sample.hpp>
#include <didpix/pipe/image.hpp>
#include <memory>

namespace didpix::apps::playground {

/// Explicit destination dimensions in pixels. For a crop they describe the
/// retained area. Projective maps use continuous pixel edges.
struct Warp {
    pipe::Warp operation;
    int width, height;
    pipe::Sampling sampling = {};
};

/// Only Color changes the stored channel format. Give it an explicit target.
struct Effect {
    pipe::Effect operation;
    std::optional<img::Format> target = {};
};

using Operation = std::variant<Warp, Effect, pipe::Packing>;

struct Step {
    data::Id id;
    Operation operation;
    bool enabled = true;
};

/// Editing returns a new version. A plan or a preview can safely retain the
/// previous revision. Stage identities never depend on their positions.
class Recipe {
public:
    explicit Recipe(data::Version version, std::vector<Step> steps = {}, size_t limit = 4096);

    [[nodiscard]] data::Version version() const noexcept { return version_; }

    [[nodiscard]] std::span<const Step> steps() const & noexcept { return *steps_; }

    std::span<const Step> steps() const && = delete;
    [[nodiscard]] size_t index(data::Id id) const;
    [[nodiscard]] Recipe insert(size_t position, Step step) const;
    [[nodiscard]] Recipe erase(data::Id id) const;
    [[nodiscard]] Recipe move(data::Id id, size_t position) const;
    [[nodiscard]] Recipe enable(data::Id id, bool enabled) const;
    [[nodiscard]] Recipe adjust(data::Id id, Operation operation) const;

    /// Compare exact immutable storage. Independent edits may share a revision number.
    [[nodiscard]] bool same(const Recipe &other) const noexcept { return steps_ == other.steps_; }

private:
    data::Version version_;
    size_t limit_;
    std::shared_ptr<const std::vector<Step>> steps_;
    [[nodiscard]] Recipe next(std::vector<Step> steps) const;
};

} // namespace didpix::apps::playground
