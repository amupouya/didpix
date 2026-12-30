#pragma once

/// @file
/// @brief Export a pinned queue and trace human decisions to the original evidence.

#include <didpix/apps/review/decision.hpp>
#include <didpix/apps/review/queue.hpp>

namespace didpix::apps::review {

/// One completed inspection, including clean samples with zero findings.
/// Dispositions are the final ones for this review pass. Preserve earlier
/// attempts separately in ann::Review. The order of visits is immaterial.
struct Visit {
    data::Ref sample;
    std::uint64_t duration_ms;
    std::vector<Decision> decisions = {};
};

struct Entry {
    std::size_t position;
    std::optional<std::size_t> decision;
};

/// Entries index the queue and the corresponding visit. No result record
/// or queue exclusion is dropped when a host filters its exported rows.
struct Manifest {
    std::vector<Entry> confirmed, corrected, rejected, deferred;
    std::vector<std::size_t> pending;
};

class Audit {
public:
    /// Adopt the frozen selection, check all visit identities and index final
    /// dispositions. Duplicate finding IDs cannot inflate the error count.
    Audit(Queue queue, std::vector<Visit> visits, data::Limits limits = {});

    [[nodiscard]] const Queue &queue() const & noexcept { return queue_; }

    const Queue &queue() const && = delete;

    [[nodiscard]] const Manifest &manifest() const & noexcept { return manifest_; }

    const Manifest &manifest() const && = delete;
    /// Null means pending. An inspected sample with zero issues is explicit.
    [[nodiscard]] const Visit *visit(std::size_t position) const &;
    const Visit *visit(std::size_t) const && = delete;
    [[nodiscard]] const Decision &decision(Entry entry) const &;
    const Decision &decision(Entry) const && = delete;
    /// Exact truth/prediction cell. An absent prediction denotes abstention.
    [[nodiscard]] std::vector<Entry> trace(eval::Id truth, std::optional<eval::Id> prediction,
                                           data::Limits limits = {}) const;

private:
    Queue queue_;
    std::vector<Visit> visits_;
    std::vector<std::size_t> index_;
    Manifest manifest_;
};

} // namespace didpix::apps::review
