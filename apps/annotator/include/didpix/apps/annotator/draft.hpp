#pragma once

/// @file
/// @brief Keep unsent edits recoverable through offline periods and conflicting saves.

#include <didpix/apps/annotator/edit.hpp>
#include <didpix/data/sample.hpp>

namespace didpix::apps::annotator {

enum class Status { saved, pending, saving, offline, conflict };
enum class Outcome { accepted, offline, conflict };

/// Each writer session has a host-assigned unique nonce. Equal numeric heads
/// from different tabs do not establish that the same content was saved.
struct Ticket {
    data::Version expected;
    data::Id writer, request, head;
    bool operator==(const Ticket &) const = default;
};

/// A host may persist this ordered command log beside its original snapshot.
/// Keep preceding commands needed by undo even across saved boundaries.
struct Event {
    data::Id head;
    ann::Direction direction;
    std::optional<Gesture> gesture = {};
    bool acknowledged = false;
};

class Draft {
public:
    Draft(data::Version base, data::Id writer, ann::Document document, std::size_t history_bytes);

    [[nodiscard]] const ann::Revisions &history() const & noexcept { return history_; }

    const ann::Revisions &history() const && = delete;
    [[nodiscard]] Status status() const noexcept;

    [[nodiscard]] data::Version durable() const noexcept { return durable_; }

    [[nodiscard]] std::optional<data::Version> conflict() const noexcept { return conflict_; }

    /// A prepared preview must belong to this document. Undo and redo publish
    /// new local revisions and remain possible while the host is offline.
    void apply(std::shared_ptr<const ann::Edit> edit, std::stop_token stop = {});
    void undo(data::Id head, std::stop_token stop = {});
    void redo(data::Id head, std::stop_token stop = {});
    /// Start one conditional save. The host writes only through ticket.head.
    [[nodiscard]] Ticket begin();
    /// Accept only the outstanding ticket. A lost comparison leaves the local
    /// history intact. Reconcile explicitly against a fresh host snapshot.
    void finish(Ticket ticket, Outcome outcome, data::Version observed);

private:
    ann::Revisions history_;
    data::Version durable_;
    data::Id writer_, sequence_ = 0;
    bool offline_ = false;
    std::optional<Ticket> active_;
    std::optional<data::Version> conflict_;
};

/// Replay on a freshly loaded, pinned original. A malformed or interrupted
/// log cannot publish a partially restored document. Use a fresh writer ID.
[[nodiscard]] Draft recover(data::Version base, data::Id writer, ann::Document original,
                            std::span<const Event> log, std::size_t history_bytes,
                            data::Limits limits = {});

} // namespace didpix::apps::annotator
