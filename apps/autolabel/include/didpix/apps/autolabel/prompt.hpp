#pragma once
/// @file
/// @brief Target-local prompt revisions and one bounded, coalescing feature slot.
#include <didpix/apps/autolabel/scope.hpp>
#include <didpix/apps/autolabel/profile.hpp>
#include <condition_variable>
#include <functional>
#include <variant>

namespace didpix::apps::autolabel {
using Action =
    std::variant<predict::Click, geo::XYXY, std::shared_ptr<const mask::Runs>, std::string>;

class Prompts {
public:
    Prompts(Source target, ProfileRef profile, geo::Extent2 size, uint64_t generation = 0,
            size_t actions = 512, size_t bytes = 1u << 24);
    void add(Action);
    bool undo();
    bool redo();

    [[nodiscard]] geo::Extent2 size() const noexcept { return size_; }

    [[nodiscard]] uint64_t generation() const noexcept { return generation_; }

    [[nodiscard]] const Source &target() const & noexcept { return target_; }

    [[nodiscard]] ProfileRef profile() const noexcept { return profile_; }

    [[nodiscard]] predict::Prompt current() const;
    [[nodiscard]] predict::Guidance guidance(const pipe::Path &) const;

private:
    struct Step {
        Action value;
        size_t bytes, clicks;
    };

    Source target_;
    ProfileRef profile_;
    geo::Extent2 size_;
    uint64_t generation_;
    size_t actions_, bytes_, cursor_ = 0;
    std::vector<Step> history_;
    void check_generation() const;
};

struct FeatureKey {
    Source source;
    predict::Key encoder;
    /// Pin support, transform, sidecars and any conditioning that changes the encoder output.
    std::string support;
    bool operator==(const FeatureKey &) const = default;
};

class Features {
public:
    explicit Features(size_t bytes);
    using Encode = std::function<void(predict::Embedding &)>;
    /// Concurrent requests for the same key share one encode. A different key cannot
    /// displace a live lease. No host code executes while the slot mutex is held.
    [[nodiscard]] std::shared_ptr<const predict::Embedding>
    acquire(const FeatureKey &, const Encode &, std::stop_token stop = {});
    void invalidate();

private:
    size_t bytes_;
    std::mutex mutex_;
    std::condition_variable_any ready_;
    std::optional<FeatureKey> key_;
    std::shared_ptr<const predict::Embedding> owner_;
    bool running_ = false;
};
} // namespace didpix::apps::autolabel
