#pragma once

/// @file
/// @brief Define immutable, versioned augmentation distributions and synchronized input identities.

#include <didpix/data/sample.hpp>
#include <didpix/pipe/image.hpp>
#include <didpix/pipe/replay.hpp>
#include <memory>

namespace didpix::apps::augmentor {

struct Source {
    data::Ref ref;
    int width, height;
    img::Format format;
    img::DType dtype = img::DType::u8;
    bool operator==(const Source &) const = default;
};

/// The optional group replaces the sample ID in draw scopes for synchronized views.
struct Seed {
    data::Id seed, variation = 0;
    std::optional<data::Id> group = {};
    bool operator==(const Seed &) const = default;
};

struct Warp {
    pipe::Warp operation;
    int width, height;
    pipe::Sampling sampling = {};
};

struct Effect {
    pipe::Effect operation;
    std::optional<img::Format> target = {};
};

/// Uniform integer origin within the current frame or a named subwindow.
struct Crop {
    int width, height;
    std::optional<pipe::Window> within = {};
};

enum class Parameter { saturation, sigma, sharpness, threshold };

/// A continuous half-open interval. Equal endpoints denote a constant.
struct Uniform {
    Parameter parameter;
    double low, high;
    int kernel = 3;
};

using Transform = std::variant<Warp, Effect, Crop, Uniform>;

struct Option {
    Transform transform;
    double weight = 1;
};

/// Gate once, then select exactly one weighted alternative on success.
struct Stage {
    data::Id id;
    std::vector<Option> options;
    double probability = 1;
};

class Recipe {
public:
    explicit Recipe(data::Version version, std::vector<Stage> stages, size_t limit = 4096);

    [[nodiscard]] data::Version version() const noexcept { return version_; }

    [[nodiscard]] std::span<const Stage> stages() const & noexcept { return *stages_; }

    std::span<const Stage> stages() const && = delete;

private:
    data::Version version_;
    std::shared_ptr<const std::vector<Stage>> stages_;
};

} // namespace didpix::apps::augmentor
