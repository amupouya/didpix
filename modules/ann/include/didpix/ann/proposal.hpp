#pragma once

/// @file
/// @brief Immutable candidate evidence and auditable human decisions.

#include <didpix/ann/object.hpp>
#include <memory>

namespace didpix::ann {

/// Fingerprints identify caller-pinned inputs. A new prompt generation
/// invalidates outstanding work without touching human edits.
struct Context {
    SampleId sample;
    std::uint64_t resource, snapshot, schema, model, config, mapping, generation;
    std::optional<ObjectKey> target = {};
    auto operator<=>(const Context &) const = default;
};

/// Preserve the original confidence, model context and canonical candidate identity.
struct Candidate {
    std::uint64_t id, payload;
    Context context;
    double confidence;

    /// Canonical evidence bytes supplied by the adapter. A hash alone is
    /// insufficient to establish exact equivalence.
    std::string identity;
};

/// A deferred suggestion remains available for a later decision.
enum class Disposition : std::uint8_t { suggested, deferred, rejected, accepted, edited };

/// Associate an author's decision with the resulting object revision when applicable.
struct Resolution {
    Disposition state;
    std::uint64_t author;
    std::int64_t time;
    std::string reason;
    std::optional<ObjectKey> result = {};
};

/// Shared immutable payload. A deferred decision remains in the audit
/// trail when the proposal is resumed against current evidence.
class Proposal {
public:
    /// Validate and retain the original suggestion independently of future decisions.
    explicit Proposal(Candidate candidate);

    [[nodiscard]] const Candidate &candidate() const & noexcept { return *candidate_; }

    const Candidate &candidate() const && = delete;

    /// Return the latest disposition while retaining the original candidate and decision
    /// history.
    [[nodiscard]] Disposition state() const noexcept;

    /// Borrow the decision history in publication order.
    [[nodiscard]] std::span<const Resolution> history() const & noexcept { return history_; }

    std::span<const Resolution> history() const && = delete;

    /// Return a new history only if the current context still matches the candidate.
    [[nodiscard]] Proposal decide(const Context &current, Resolution resolution,
                                  const Object *result = nullptr) const;

private:
    std::shared_ptr<const Candidate> candidate_;
    std::vector<Resolution> history_;
    friend class Rejections;
};

/// Reuse one sorted index per audit selection without copying payloads.
class Rejections {
public:
    /// Index rejected evidence once for repeated candidate checks.
    explicit Rejections(std::span<const Proposal> proposals);

    /// Suppress exact repeated evidence in the same context.
    [[nodiscard]] bool suppress(const Candidate &candidate) const;

private:
    std::vector<std::shared_ptr<const Candidate>> rejected_;
};

} // namespace didpix::ann
