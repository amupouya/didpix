#include <didpix/ann/revision.hpp>
#include <limits>
#include <utility>

namespace didpix::ann {

Revisions::Revisions(Document document, std::size_t limit)
    : document_(std::move(document)), limit_(limit), saved_(document_.head()), floor_(saved_) {}

void Revisions::apply(std::shared_ptr<const Edit> edit, const std::stop_token &stop) {
    if (!edit) {
        throw std::invalid_argument("Missing draft");
    }
    const auto base = edit->base();
    advance(base, Direction::apply, std::move(edit), stop);
}

void Revisions::undo(std::uint64_t expected, const std::stop_token &stop) {
    if (expected != document_.head()) {
        throw Conflict("Stale undo");
    }
    if (undo_.empty()) {
        throw std::out_of_range("Undo floor reached");
    }
    advance(expected, Direction::undo, undo_.back().edit, stop);
}

void Revisions::redo(std::uint64_t expected, const std::stop_token &stop) {
    if (expected != document_.head()) {
        throw Conflict("Stale redo");
    }
    if (redo_.empty()) {
        throw std::out_of_range("No redo branch");
    }
    advance(expected, Direction::redo, redo_.back().edit, stop);
}

void Revisions::advance(std::uint64_t expected, Direction direction,
                        std::shared_ptr<const Edit> edit, const std::stop_token &stop) {
    if (expected != document_.head()) {
        throw Conflict("Stale draft");
    }
    if (expected == std::numeric_limits<std::uint64_t>::max()) {
        throw std::overflow_error("Head exhausted");
    }
    if (stop.stop_requested()) {
        throw std::runtime_error("Revision cancelled");
    }
    const bool fresh = direction == Direction::apply;
    const auto next = expected + 1;
    auto remaining = used_;
    if (fresh) {
        for (const auto &item : redo_) {
            if (item.last <= saved_) {
                remaining -= sizeof(Slot) + item.edit->bytes();
            }
        }
    }
    // Compute the eviction plan before touching either the history or
    // the document. Never evict an unsaved entry or the current undo target.
    std::size_t need = sizeof(Receipt);
    if (fresh) {
        if (limit_ < need + sizeof(Slot) || edit->bytes() > limit_ - need - sizeof(Slot)) {
            throw std::length_error("Gesture exceeds history limit");
        }
        need += sizeof(Slot) + edit->bytes();
    }
    auto keep = undo_.begin();
    while (need > limit_ - remaining) {
        if (keep == undo_.end() || keep->last > saved_ ||
            (direction == Direction::undo && std::next(keep) == undo_.end())) {
            throw std::length_error("Protected history exceeds limit");
        }
        remaining -= sizeof(Slot) + keep->edit->bytes();
        ++keep;
    }

    std::list<Slot> staged;
    if (fresh) {
        staged.push_back({edit, next});
    }
    std::list<Receipt> receipt{{next, direction, edit}};
    document_.publish(*edit, expected, direction, stop);
    // All allocations and validation have completed. Only list splices,
    // destruction and scalar assignments follow publication.
    while (undo_.begin() != keep) {
        floor_ = undo_.front().last;
        undo_.pop_front();
    }
    if (fresh) {
        while (!redo_.empty()) {
            if (redo_.front().last <= saved_) {
                redo_.pop_front();
            } else {
                retired_.splice(retired_.end(), redo_, redo_.begin());
            }
        }
        undo_.splice(undo_.end(), staged);
    } else {
        auto &src = direction == Direction::undo ? undo_ : redo_;
        auto &dest = direction == Direction::undo ? redo_ : undo_;
        src.back().last = next;
        dest.splice(dest.end(), src, std::prev(src.end()));
    }
    pending_.splice(pending_.end(), receipt);
    used_ = remaining + need;
}

void Revisions::acknowledge(std::uint64_t expected) {
    if (expected != document_.head()) {
        throw Conflict("Stale acknowledgement");
    }
    for (const auto &slot : retired_) {
        used_ -= sizeof(Slot) + slot.edit->bytes();
    }
    retired_.clear();
    used_ -= pending_.size() * sizeof(Receipt);
    pending_.clear();
    saved_ = expected;
}

} // namespace didpix::ann
