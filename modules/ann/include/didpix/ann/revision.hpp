#pragma once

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
    Revisions(Document document, std::size_t limit);
    [[nodiscard]] const Document &document() const & noexcept { return document_; }
    const Document &document() const && = delete;
    [[nodiscard]] const std::list<Receipt> &pending() const & noexcept { return pending_; }
    const std::list<Receipt> &pending() const && = delete;
    [[nodiscard]] std::size_t bytes() const noexcept { return used_; }
    [[nodiscard]] std::size_t undo_count() const noexcept { return undo_.size(); }
    [[nodiscard]] std::size_t redo_count() const noexcept { return redo_.size(); }
    [[nodiscard]] std::uint64_t floor() const noexcept { return floor_; }
    [[nodiscard]] std::uint64_t saved() const noexcept { return saved_; }

    /// The caller retains its immutable draft on conflict or budget failure.
    void apply(std::shared_ptr<const Edit> edit, const std::stop_token &stop = {});
    void undo(std::uint64_t expected, const std::stop_token &stop = {});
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
