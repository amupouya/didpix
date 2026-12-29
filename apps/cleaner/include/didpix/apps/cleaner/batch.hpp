#pragma once

/// @file
/// @brief Preflight a pinned collection and verify paired temporary artifacts.

#include <didpix/apps/cleaner/verify.hpp>
#include <functional>

namespace didpix::apps::cleaner {

/// One immutable source and destination per origin. Without an explicit
/// override, apply the stored EXIF orientation once before dropping metadata.
struct Job {
    pipe::Origin origin;
    io::Reader source;
    std::span<const pipe::Label> labels;
    Output output = {};
    std::optional<geo::Extent2> size = {};
    std::optional<unsigned> orientation = {};
    img::Sample sample = img::Sample::linear;
};

struct Budget {
    media::Limits media = {};
    pipe::LabelLimits labels = {};
    std::uint64_t total_bytes = 1ull << 32;
};

struct Batch {
    std::size_t requested = 0, staged = 0, verified = 0;
    std::uint64_t bytes = 0;
    std::optional<pipe::Origin> failed = {};
    Check check{Issue::none};

    [[nodiscard]] bool passed() const noexcept {
        return requested && requested == verified && !failed;
    }
};

/// Stage must create a unique immutable pair. Both arguments are borrowed
/// until return. Read back that pair independently before processing the next.
using Stage = std::function<void(const Corrected &, std::span<const std::byte>)>;
using Reopen = std::function<Readback(pipe::Origin)>;
/// Check the full manifest and header profiles before invoking the sink.
/// Discard all staged pairs after any exception or unsuccessful result.
/// Only the host can recheck pinned revisions and publish the collection.
[[nodiscard]] Batch run(std::span<const Job> jobs, const Stage &stage, const Reopen &reopen,
                        Budget budget = {});

} // namespace didpix::apps::cleaner
