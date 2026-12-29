#pragma once

/// @file
/// @brief Bounded undo, redo and acknowledgement of durable annotation revisions.

#include <didpix/ann/edit.hpp>
#include <list>

namespace didpix::ann {

/// A receipt pins the complete difference until persistence acknowledges
/// this head. Undo and redo are themselves new, auditable revisions.
struct Receipt {
    std::uint64_t head;
    Direction direction;
    std::shared_ptr<const Edit> edit;
};

/// Single-writer history. The byte limit covers logical edit payloads,
/// history slots and outstanding receipts, excluding allocator overhead.
/// Persistence is external. No operation reports a save automatically.
class Revisions {
public:
    /// Adopt one document and apply the logical byte limit across retained history.
    Revisions(Document document, std::size_t limit);

    [[nodiscard]] const Document &document() const & noexcept { return document_; }

    const Document &document() const && = delete;

    /// Receipts remain pinned until the caller acknowledges the saved head.
    [[nodiscard]] const std::list<Receipt> &pending() const & noexcept { return pending_; }

    const std::list<Receipt> &pending() const && = delete;

    /// Logical evidence charge, including pending receipts and retained history.
    [[nodiscard]] std::size_t bytes() const noexcept { return used_; }

    [[nodiscard]] std::size_t undo_count() const noexcept { return undo_.size(); }

    [[nodiscard]] std::size_t redo_count() const noexcept { return redo_.size(); }

    /// Earliest retained history boundary after budget-driven eviction.
    [[nodiscard]] std::uint64_t floor() const noexcept { return floor_; }

    /// Most recent head acknowledged by the persistence layer.
    [[nodiscard]] std::uint64_t saved() const noexcept { return saved_; }

    /// The caller retains its immutable draft on conflict or budget failure.
    void apply(std::shared_ptr<const Edit> edit, const std::stop_token &stop = {});

    /// Restore the previous gesture only if the current head matches expected.
    void undo(std::uint64_t expected, const std::stop_token &stop = {});

    /// Reapply a retained gesture as a new revision, preserving the audit trail.
    void redo(std::uint64_t expected, const std::stop_token &stop = {});

    /// Release pending evidence only after caller-confirmed durable storage
    /// of the complete current sequence. Reject late acknowledgements.
    void acknowledge(std::uint64_t expected);

private:
    struct Slot {
        std::shared_ptr<const Edit> edit;
        std::uint64_t last;
    };

    void advance(std::uint64_t expected, Direction direction, std::shared_ptr<const Edit> edit,
                 const std::stop_token &stop);
    Document document_;
    std::size_t limit_, used_ = 0;
    std::uint64_t saved_, floor_;
    std::list<Slot> undo_, redo_, retired_;
    std::list<Receipt> pending_;
};

} // namespace didpix::ann
