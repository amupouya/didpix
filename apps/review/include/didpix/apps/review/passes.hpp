#pragma once

/// @file
/// @brief Retain independent opinions, separate gold evidence and explicit adjudication.

#include <didpix/ann/review.hpp>
#include <didpix/data/sample.hpp>

namespace didpix::apps::review {

/// One matched subject in a pinned document. A missing label is an
/// explicit absence vote. A gold reference never adds to the tally.
class Passes {
public:
    Passes(data::Ref sample, data::Version document, std::span<const ann::Opinion> input,
           std::optional<ann::Opinion> reference = {}, data::Limits limits = {});

    [[nodiscard]] data::Ref sample() const noexcept { return sample_; }

    [[nodiscard]] data::Version document() const noexcept { return document_; }

    [[nodiscard]] std::span<const ann::Opinion> originals() const & noexcept { return originals_; }

    std::span<const ann::Opinion> originals() const && = delete;

    [[nodiscard]] std::optional<ann::Opinion> reference() const noexcept { return reference_; }

    [[nodiscard]] const ann::Consensus &consensus() const & noexcept { return consensus_; }

    const ann::Consensus &consensus() const && = delete;
    /// Any dissent, gold mismatch or insufficient independent coverage requires inspection.
    [[nodiscard]] bool disputed(std::size_t minimum = 2) const noexcept;
    /// The adjudicator must be independent of the original voters. The decision
    /// cites the selected pass's evidence and preserves all other opinions.
    [[nodiscard]] ann::Adjudication decide(ann::ReviewEvent event, data::Id selected) const;

private:
    data::Ref sample_;
    data::Version document_;
    std::vector<ann::Opinion> originals_;
    std::optional<ann::Opinion> reference_;
    ann::Consensus consensus_;
};

} // namespace didpix::apps::review
