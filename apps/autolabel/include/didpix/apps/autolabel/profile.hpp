#pragma once
/// @file
/// @brief One immutable interpretation shared by a compatible group of requests.
#include <didpix/predict/score.hpp>
#include <didpix/predict/prompt.hpp>
#include <map>

namespace didpix::apps::autolabel {
enum class Route { saved, local, hosted };
enum class Task { classify, detect, masks, refine, pose2, pose3, cuboids, elements, voxels, track };
enum class Retention { selected, rows, raw };

struct Limits {
    size_t items = 8, input = 1u << 28, workspace = 1u << 28, output = 1u << 28, candidates = 65536;
    size_t fixed_batch = 0;
};

struct Spec {
    Route route;
    Task task;
    uint64_t model, config, mapping;
    std::string digest, runtime, preprocessing, axes;
    std::vector<predict::Channel> channels;
    predict::Activation activation = predict::Activation::probability;
    predict::Supports prompts = {};
    std::string endpoint = {};
    std::map<std::string, std::string> weights = {};
    std::vector<std::string> vocabulary = {};
    Retention retention = Retention::selected;
    Limits limits = {};
};

class Profile {
public:
    Profile(Spec spec, const ann::Schema &schema);

    [[nodiscard]] const Spec &spec() const & noexcept { return spec_; }

    const Spec &spec() const && = delete;

    [[nodiscard]] const predict::Classes &classes() const & noexcept { return classes_; }

    const predict::Classes &classes() const && = delete;
    /// Each row must have exactly the declared interpretation, including background channels.
    void check(std::string_view digest, std::span<const predict::Channel> channels,
               predict::Activation activation) const;

private:
    Spec spec_;
    predict::Classes classes_;
};

using ProfileRef = std::shared_ptr<const Profile>;
} // namespace didpix::apps::autolabel
