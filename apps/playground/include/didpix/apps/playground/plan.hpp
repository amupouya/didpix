#pragma once

/// @file
/// @brief Validate disabled steps, image signatures and bounded workspace before execution.

#include <didpix/apps/playground/recipe.hpp>
#include <didpix/pipe/plan.hpp>

namespace didpix::apps::playground {

/// Image formats describe stored channels. A packed result is an f32 tensor
/// with an explicit axis order and output channel count.
struct Spec {
    int width, height;
    img::Format format;
    img::DType dtype = img::DType::u8;
    std::optional<img::Axes> axes = {};
    int packed_channels = 0;
    bool operator==(const Spec &) const = default;
    [[nodiscard]] int channels() const;
    [[nodiscard]] pipe::Layout layout() const;
};

[[nodiscard]] Spec describe(img::View source);

struct Stage {
    size_t index;
    Spec output;
    size_t halo = 0;
    bool global = false;
};

/// Compile the enabled sequence, optionally stopping after a named stage.
/// Two alternating blocks cover live intermediates. Provider-private scratch
/// and caller-owned input pixels are outside this workspace budget.
class Plan {
public:
    Plan(Recipe recipe, Spec source, size_t max_bytes = 1u << 30,
         std::optional<data::Id> through = {});

    [[nodiscard]] const Recipe &recipe() const & noexcept { return recipe_; }

    const Recipe &recipe() const && = delete;

    [[nodiscard]] Spec source() const noexcept { return source_; }

    [[nodiscard]] Spec output() const noexcept {
        return stages_.empty() ? source_ : stages_.back().output;
    }

    [[nodiscard]] std::span<const Stage> stages() const & noexcept { return stages_; }

    std::span<const Stage> stages() const && = delete;

    [[nodiscard]] std::array<size_t, 2> blocks() const noexcept { return blocks_; }

    [[nodiscard]] size_t bytes() const noexcept { return blocks_[0] + blocks_[1]; }

    [[nodiscard]] std::optional<data::Id> through() const noexcept { return through_; }

private:
    Recipe recipe_;
    Spec source_;
    std::vector<Stage> stages_;
    std::array<size_t, 2> blocks_{};
    std::optional<data::Id> through_;
};

} // namespace didpix::apps::playground
