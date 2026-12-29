#pragma once

/// @file
/// @brief Preflight a complete selection, stage artifacts and check them after the last write.

#include <didpix/apps/converter/stage.hpp>
#include <didpix/apps/converter/verify.hpp>

namespace didpix::apps::converter {

/// Return independently reopened evidence. Borrowed label bytes must remain
/// valid until the next call. The host owns the temporary namespace.
using Reopen = std::function<Artifact(const Request &)>;

struct BatchOptions {
    double tolerance = 0;
    fmt::PathCase paths = fmt::PathCase::exact;
    size_t examples = 32;
    uint64_t bytes = 1ull << 32;
    data::Limits limits = {.rows = 1u << 22, .bytes = 256u << 20, .output = 1u << 20};
};

struct Preflight {
    fmt::Report losses;
    size_t blocked = 0;
    std::optional<size_t> first_blocked;

    [[nodiscard]] bool ready() const noexcept { return !blocked && losses.complete; }
};

/// Aggregate every preview, including unresolved or unapproved objects.
/// A stale manifest or conflicting destination is a caller error.
[[nodiscard]] Preflight preflight(std::span<const Plan> plans, std::span<const Request> manifest,
                                  const Mapping &mapping, const BatchOptions &options = {});

struct Batch {
    fmt::Report losses;
    size_t staged = 0, verified = 0;
    uint64_t bytes = 0;
    double max_pixels = 0;
    std::optional<size_t> failed;
    std::optional<Verification> error;

    [[nodiscard]] bool passed() const noexcept {
        return losses.complete && staged && staged == verified && !failed;
    }
};

/// The host supplies the full ordered manifest of the pinned selection.
/// Preflight every plan before staging any image. Reopen after all writes.
/// Discard the whole temporary namespace on exceptions or failed verification.
[[nodiscard]] Batch run(std::span<const Plan> plans, std::span<const Request> manifest,
                        const Mapping &mapping, const Store &store, const Reopen &reopen,
                        const BatchOptions &options = {});
} // namespace didpix::apps::converter
