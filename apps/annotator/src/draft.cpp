#include <didpix/apps/annotator/draft.hpp>
#include <limits>

namespace didpix::apps::annotator {

Draft::Draft(data::Version base, data::Id writer, ann::Document document, size_t bytes)
    : history_(std::move(document), bytes), durable_(base), writer_(writer) {
    if (base.revision != history_.document().head()) {
        throw ann::Conflict("Unexpected draft base");
    }
}

Status Draft::status() const noexcept {
    if (conflict_) {
        return Status::conflict;
    }
    if (active_) {
        return Status::saving;
    }
    if (offline_) {
        return Status::offline;
    }
    return durable_.revision == history_.document().head() ? Status::saved : Status::pending;
}

void Draft::apply(std::shared_ptr<const ann::Edit> edit, std::stop_token stop) {
    history_.apply(std::move(edit), stop);
}

void Draft::undo(data::Id head, std::stop_token stop) {
    history_.undo(head, stop);
}

void Draft::redo(data::Id head, std::stop_token stop) {
    history_.redo(head, stop);
}

Ticket Draft::begin() {
    if (active_ || conflict_ || status() == Status::saved) {
        throw ann::Conflict("No saveable draft");
    }
    if (sequence_ == std::numeric_limits<data::Id>::max()) {
        throw std::overflow_error("Save sequence exhausted");
    }
    active_ = Ticket{durable_, writer_, ++sequence_, history_.document().head()};
    return *active_;
}

void Draft::finish(Ticket ticket, Outcome outcome, data::Version observed) {
    if (active_ != ticket || observed.id != durable_.id || outcome > Outcome::conflict) {
        throw ann::Conflict("Unrelated save response");
    }
    if (outcome == Outcome::accepted) {
        if (observed.revision != ticket.head) {
            throw ann::Conflict("Unexpected saved head");
        }
        // Revisions releases receipts only for the complete current sequence.
        // An older successful write moves the CAS base but leaves newer work pending.
        if (history_.document().head() == ticket.head) {
            history_.acknowledge(ticket.head);
        }
        durable_ = observed;
    } else if (outcome == Outcome::conflict) {
        conflict_ = observed;
    }
    offline_ = outcome == Outcome::offline;
    active_.reset();
}

Draft recover(data::Version base, data::Id writer, ann::Document original,
              std::span<const Event> log, size_t bytes, data::Limits limits) {
    limits.check(log.size());
    Draft draft(base, writer, std::move(original), bytes);
    for (auto &step : log) {
        limits.check();
        auto &doc = draft.history().document();
        if (step.head != doc.head() || step.direction > ann::Direction::redo ||
            (step.direction == ann::Direction::apply) != step.gesture.has_value()) {
            throw ann::Conflict("Discontinuous draft journal");
        }
        if (step.gesture) {
            draft.apply(preview(doc, *step.gesture, limits.stop), limits.stop);
        } else if (step.direction == ann::Direction::undo) {
            draft.undo(step.head, limits.stop);
        } else {
            draft.redo(step.head, limits.stop);
        }
        if (step.acknowledged) {
            auto ticket = draft.begin();
            draft.finish(ticket, Outcome::accepted, {base.id, ticket.head});
        }
    }
    return draft;
}

} // namespace didpix::apps::annotator
