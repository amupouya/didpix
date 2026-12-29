#pragma once

/// @file
/// @brief Immutable sampled choices and compatibility checks for pipeline replay.

#include <didpix/pipe/graph.hpp>
#include <didpix/pipe/sample.hpp>
#include <variant>

namespace didpix::pipe {

/// Include logical shape, axis order, scalar type and the version of any
/// calibration used to interpret a source. IDs are stable across batches.
struct InputKey {
    Id port, source, revision;
    std::vector<std::size_t> shape;
    Type type;
    std::optional<Id> calibration = {};
    bool operator==(const InputKey &) const = default;
};

enum class DrawKind { gate, integer, real, subset, crop };

struct DrawSpec {
    Id id;
    DrawKind kind;
    bool operator==(const DrawSpec &) const = default;
};

/// settings pins deterministic parameters and semantic conventions at this
/// stage, including interpolation, units and any donor selection rules.
struct StageKey {
    Id stage;
    Operation operation;
    Id settings;
    std::vector<DrawSpec> draws;
    bool operator==(const StageKey &) const = default;
};

struct RunKey {
    Id recipe, seed, subject, variation;
    bool group;
    Id policy;
    std::string backend;
    double tolerance;
    std::vector<InputKey> inputs;
    std::vector<StageKey> stages;
    std::uint32_t sampler = Sampler::version;
    bool operator==(const RunKey &) const = default;
};

using Choice = std::variant<bool, std::uint64_t, double, std::vector<std::size_t>, CropChoice>;

struct Draw {
    Scope scope;
    Choice value;
};

struct Resolved {
    Id stage;
    bool skipped;
    std::vector<Draw> draws;
};

struct ReplayLimits {
    std::size_t stages = 65536;
    std::size_t draws = 1u << 20;
    std::size_t indices = 1u << 24;
    std::stop_token stop = {};
};

/// Bind stable draw identity to the current recipe and sample or group.
[[nodiscard]] Scope scope(const RunKey &key, Id stage, Id draw);

/// Require the exact selected inputs and active schedule, in plan order.
void validate(const Graph &graph, const Selection &selected, const RunKey &key);

enum class ReplayMode { exact, policy, fork };

/// One index into Recording::choices per requested stage. Only a fork can
/// contain gaps. Reused decisions retain their original scopes.
struct Reuse {
    std::vector<std::optional<std::size_t>> indices;
    bool derived;
};

class Recording {
public:
    /// Seal supplied choices after checking completeness, types and scopes.
    /// No sampling occurs during construction or matching.
    Recording(RunKey key, std::vector<Resolved> choices, ReplayLimits limits = {});

    [[nodiscard]] const RunKey &key() const & noexcept { return key_; }

    const RunKey &key() const && = delete;

    [[nodiscard]] std::span<const Resolved> choices() const & noexcept { return choices_; }

    std::span<const Resolved> choices() const && = delete;

    /// A policy replay changes only policy. A fork may reuse compatible
    /// stages under a new recipe revision and explicitly reports other gaps.
    [[nodiscard]] Reuse match(const RunKey &request, ReplayMode mode = ReplayMode::exact,
                              ReplayLimits limits = {}) const;

private:
    RunKey key_;
    std::vector<Resolved> choices_;
};

} // namespace didpix::pipe
