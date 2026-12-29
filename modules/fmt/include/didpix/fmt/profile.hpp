#pragma once

/// @file
/// @brief Versioned format contracts and deterministic evidence matching.

#include <array>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stop_token>
#include <string>
#include <vector>

namespace didpix::fmt {

/// An extensible wire convention. The family includes its publisher namespace.
struct ProfileKey {
    std::string family, version, dialect, modality, task;
    auto operator<=>(const ProfileKey &) const = default;
};

enum class Operation : std::uint8_t { inspect, read, write, round_trip };
enum class Status : std::uint8_t { untested, verified, partial, unsupported };

/// Partial support must name the limitation. Verification requires a reference.
struct Support {
    Status status = Status::untested;
    std::string reason = {}, reference = {};
    std::vector<std::string> fields = {}, required = {};
    bool operator==(const Support &) const = default;
};

/// Capability evidence is independent of backend availability in this build.
struct Profile {
    ProfileKey key;
    std::string units, coordinates;
    std::array<Support, 4> operations = {};
    bool available = true;

    /// Return the support status and limitations for a single operation.
    [[nodiscard]] const Support &describe(Operation operation) const &;
    const Support &describe(Operation) const && = delete;
};

enum class Signal : std::uint8_t { hint, structure, missing, contradicts };

/// A probe supplies facts for one candidate. Locations refer to the caller's
/// immutable resource inventory. An extension alone is only a hint.
struct Evidence {
    ProfileKey key;
    Signal signal;
    std::uint64_t resource, offset;
    std::string detail;
    auto operator<=>(const Evidence &) const = default;
};
enum class Resolution : std::uint8_t { unknown, insufficient, conflicting, ambiguous, unique };

struct Candidate {
    ProfileKey key;
    bool available;
    bool confirmed;
    bool operator==(const Candidate &) const = default;
};

struct Match {
    Resolution state;
    std::vector<Candidate> candidates;

    /// Indices into the supplied evidence, including contradictions.
    std::vector<std::size_t> witnesses;
};

struct ProbeLimits {
    std::size_t observations = 65536, candidates = 4096;
    std::stop_token stop = {};
};

/// Own a sorted, immutable set of descriptors supplied by the caller.
/// No parser or process-global registry is required.
class Profiles {
public:
    explicit Profiles(std::vector<Profile> profiles);

    [[nodiscard]] std::span<const Profile> entries() const & noexcept { return entries_; }

    std::span<const Profile> entries() const && = delete;

    /// Find the exact profile key, including version and task, or return null.
    [[nodiscard]] const Profile *find(const ProfileKey &key) const & noexcept;
    const Profile *find(const ProfileKey &) const && = delete;

    /// A confirmed match needs structural evidence, no missing prerequisites
    /// and a complete probe. Explicit selection cannot override contradictions.
    [[nodiscard]] Match match(std::span<const Evidence> facts, bool complete,
                              const std::optional<ProfileKey> &selected = {},
                              const ProbeLimits &limits = {}) const;

private:
    std::vector<Profile> entries_;
};

} // namespace didpix::fmt
