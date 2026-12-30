#pragma once

/// @file
/// @brief Select reproducible uniform audits, ranked work and explicit quota deficits.

#include <didpix/apps/review/budget.hpp>
#include <didpix/apps/review/rank.hpp>
#include <string_view>

namespace didpix::apps::review {

enum class Mode { uniform, ranked };
enum class Axis { category, source };

struct Quota {
    Axis axis;
    data::Id id;
    std::size_t minimum;
    auto operator<=>(const Quota &) const = default;
};

struct Config {
    data::Id queue, seed;
    Budget budget;
    Mode mode = Mode::uniform;
    Scoring scoring = {};
    std::vector<Quota> quotas = {};
    /// Farthest-first traversal is confined to this many top distinct groups.
    /// Zero disables diversity. Supply embeddings from one pinned profile.
    std::size_t shortlist = 0;
    std::optional<data::Version> profile = {};
    std::size_t max_features = 1u << 26;
    bool operator==(const Config &) const = default;
};

struct Embedding {
    data::Ref ref;
    std::span<const float> values;
};
enum class Reason { audit, uniform, quota, priority, diversity, fallback };

struct Pick {
    Sample sample;
    data::Ref group;
    Score score;
    Reason reason;
    bool repeat;
    std::optional<Quota> quota = {};
};

[[nodiscard]] std::string_view explain(Reason reason);

struct Coverage {
    Quota requested;
    std::size_t actual;

    [[nodiscard]] std::size_t shortfall() const noexcept {
        return actual < requested.minimum ? requested.minimum - actual : 0;
    }
};

struct Queue {
    data::Version snapshot;
    Config config;
    /// The audit occupies a prefix and never contributes to targeted quotas.
    std::size_t audit;
    std::vector<Pick> items;
    std::vector<Coverage> coverage;
    std::vector<Member> excluded;
};

/// Uniform mode is a simple random sample. Ranked mode uses soft minima
/// in declaration order, then fills from unused groups before repeats.
/// Report actual deficits, without claiming that no other solution exists.
[[nodiscard]] Queue choose(const Scope &scope, Config config,
                           std::span<const Evidence> signals = {},
                           std::span<const Embedding> embeddings = {}, data::Limits limits = {});

} // namespace didpix::apps::review
