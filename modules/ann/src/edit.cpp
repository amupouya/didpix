#include <didpix/ann/edit.hpp>
#include <didpix/mask/ops.hpp>
#include <algorithm>
#include <limits>
#include <utility>

namespace didpix::ann {

namespace {

void checkpoint(const std::stop_token &stop) {
    if (stop.stop_requested()) {
        throw std::runtime_error("Edit cancelled");
    }
}

void require(bool ok, const char *reason) {
    if (!ok) {
        throw std::invalid_argument(reason);
    }
}

void protect_keys(const Record &old, const Record *next) {
    if (!old.track || (next && old.track == next->track)) {
        return;
    }
    for (const auto &key : old.track->keys()) {
        if (!key.locked) {
            continue;
        }
        require(next && next->track, "Cannot remove a locked anchor");
        auto keys = next->track->keys();
        const auto it = std::ranges::lower_bound(keys, key.at, {}, &Keyframe::at);
        require(it != keys.end() && it->at == key.at && it->locked && it->shape == key.shape &&
                    it->tick == key.tick && it->visibility == key.visibility &&
                    it->generated == key.generated,
                "Locked keyframe changed");
    }
}

// A deleted record keeps its ID reserved. Distinguish a tombstone from a
// previously unseen target when validating a creation.
void check_change(const Change &change, const Record *old, bool reserved, std::size_t &remaining) {
    const auto id = change.id;
    if (change.expected) {
        if (!old || old->object.key.version != *change.expected) {
            throw Conflict("Stale object version");
        }
        require(!old->locked, "Locked object");
        protect_keys(*old, change.replacement ? &*change.replacement : nullptr);
    } else {
        if (reserved) {
            throw Conflict("Object ID already used");
        }
        if (!remaining) {
            throw std::length_error("Document ID limit exceeded");
        }
        --remaining;
    }
    if (change.policy) {
        const auto &d = *change.policy;
        require(d.object == id && d.action == (change.replacement ? Action::keep : Action::drop),
                "Unresolved policy decision");
    }
}

void prepare_record(Record &record, const Record *old, ObjectId id, bool allow_loss) {
    const auto key = record.object.key;
    require(key.id == id && (!old || (key.version > old->object.key.version &&
                                      old->object.sample == record.object.sample)),
            "Invalid replacement identity");
    if (old && !allow_loss) {
        require((!old->track || record.track) && (!old->views || record.views),
                "Unacknowledged evidence loss");
        std::vector<ShapeId> retained;
        retained.reserve(record.shapes.size());
        for (const auto &a : record.shapes) {
            retained.push_back(a.get().id);
        }
        std::ranges::sort(retained);
        for (const auto &a : old->shapes) {
            require(std::ranges::binary_search(retained, a.get().id),
                    "Unacknowledged shape removal");
        }
    }
    if (old && old->review) {
        record.review = old->review;
        record.review->revise(key);
    } else {
        record.review.emplace(key);
    }
}

// The target version belongs to the current document. An accepted result
// must instead refer to a replacement in this same proposed edit.
const Object *answer_result(const Document &document, SchemaVersion version, const Answer &a,
                            std::span<const Difference> changes) {
    if (a.current.schema != version) {
        throw Conflict("Stale proposal schema");
    }
    if (a.current.target) {
        auto r = document.find(a.current.target->id);
        if (!r || r->object.key != *a.current.target || r->object.sample != a.current.sample) {
            throw Conflict("Stale proposal target");
        }
    }
    const Object *result = nullptr;
    if (a.result) {
        auto it = std::ranges::lower_bound(changes, *a.result, {}, &Difference::id);
        require(it != changes.end() && it->id == *a.result && it->after,
                "Missing acceptance change");
        require(!a.incoming || a.current.target || !it->before,
                "A new proposal cannot overwrite an unrelated object");
        result = &it->after->object;
    }

    return result;
}

} // namespace

BoundShape::BoundShape(Attachment value, const ShapeSource &source, bool allow_outside) {
    require(validate(value, source) || allow_outside, "Unacknowledged out-of-frame shape");
    value_ = std::make_shared<const Attachment>(std::move(value));
}

Document::Document(std::shared_ptr<const Schema> schema, std::uint64_t head, EditLimits limits,
                   std::vector<Record> records, std::vector<Proposal> proposals,
                   std::vector<Coverage> scopes, std::map<ObjectId, mask::Tiles> masks)
    : schema_(std::move(schema)), head_(head), limits_(limits), scopes_(std::move(scopes)),
      masks_(std::move(masks)) {
    require(bool(schema_), "Missing schema");
    if (records.size() > limits.records || proposals.size() > limits.records ||
        scopes_.size() > limits.records) {
        throw std::length_error("Document limit exceeded");
    }
    for (const auto &c : scopes_) {
        require(assess(c, *schema_, {}, true).eligible(), "Invalid protected negative scope");
    }
    for (auto &r : records) {
        check(r, {}, {});
        const auto id = r.object.key.id;
        require(records_.emplace(id, std::make_shared<const Record>(std::move(r))).second,
                "Duplicate record");
    }
    for (auto &p : proposals) {
        const auto id = p.candidate().id;
        require(proposals_.emplace(id, std::make_shared<const Proposal>(std::move(p))).second,
                "Duplicate proposal");
    }
    for (const auto &[id, tiles] : masks_) {
        require(find(id), "Missing mask owner");
    }
    graph({}, {});
}

const Record *Document::find(ObjectId id) const & noexcept {
    const auto it = records_.find(id);
    return it == records_.end() ? nullptr : it->second.get();
}

const Proposal &Document::proposal(std::uint64_t id) const & {
    return *proposals_.at(id);
}

const mask::Tiles &Document::mask(ObjectId id) const & {
    if (!find(id)) {
        throw std::out_of_range("Inactive mask owner");
    }
    return masks_.at(id);
}

void Document::check(const Record &r, std::span<const Intersection> overlaps,
                     const std::stop_token &stop) const {
    const auto &o = r.object;
    validate(o, *schema_, limits_.attributes, stop);
    require(o.layer == Layer::annotation, "Expected an annotation");
    require(!r.review || r.review->target() == o.key, "Review targets another revision");
    require(!r.track || r.track->object() == o.key.id, "Track object mismatch");
    if (r.views) {
        for (const auto &v : r.views->rows()) {
            require(v.key.object.id == o.key.id && v.key.object.version <= o.key.version,
                    "Stale view identity");
        }
    }
    for (const auto &edge : r.links) {
        require(edge.from == o.key.id, "Wrong relation owner");
    }
    std::vector<ShapeId> ids;
    ids.reserve(r.shapes.size());
    for (const auto &handle : r.shapes) {
        const auto &a = handle.get();
        require(a.object.id == o.key.id && a.object.version <= o.key.version,
                "Shape object mismatch");
        ids.push_back(a.id);
    }
    std::ranges::sort(ids);
    require(std::ranges::adjacent_find(ids) == ids.end(), "Duplicate attachment");
    require(overlaps.empty() || overlaps.size() == scopes_.size(), "Wrong scope evidence count");
    for (std::size_t i = 0; i < scopes_.size(); ++i) {
        const auto &s = scopes_[i].scope;
        if (s.sample != o.sample) {
            continue;
        }
        const auto overlap = !(s.region || s.observation || s.time)
                                 ? Intersection::yes
                                 : (overlaps.empty() ? Intersection::unknown : overlaps[i]);
        for (const auto &label : o.labels) {
            const Fact f{o.sample, label.id, o.key.id, overlap};
            require(assess(scopes_[i], *schema_, std::span(&f, 1), true, stop).eligible(),
                    "Negative coverage conflict");
        }
    }
}

// Only topology-changing gestures need the full graph. Scalar changes
// and mask strokes never enumerate the document.
void Document::graph(std::span<const Difference> changes, const std::stop_token &stop) const {
    std::vector<ObjectId> ids;
    std::vector<Relation> relations;
    ids.reserve(records_.size());
    auto add = [&](const Record *r) {
        if (!r) {
            return;
        }
        ids.push_back(r->object.key.id);
        if (r->links.size() > limits_.relations - relations.size()) {
            throw std::length_error("Relation limit exceeded");
        }
        relations.insert(relations.end(), r->links.begin(), r->links.end());
    };
    auto it = changes.begin();
    for (const auto &[id, old] : records_) {
        checkpoint(stop);
        while (it != changes.end() && it->id < id) {
            add((it++)->after.get());
        }
        if (it != changes.end() && it->id == id) {
            add((it++)->after.get());
        } else {
            add(old.get());
        }
    }
    while (it != changes.end()) {
        add((it++)->after.get());
    }
    if (!relations.empty()) {
        validate_relations(ids, relations, stop);
    }
}

Edit Document::preview(Batch batch, const std::stop_token &stop) const {
    checkpoint(stop);
    if (batch.head != head_) {
        throw Conflict("Stale edit head");
    }
    if (batch.changes.size() > limits_.records || batch.answers.size() > limits_.records) {
        throw std::length_error("Batch record limit exceeded");
    }
    require(!batch.reason.empty() && (!batch.changes.empty() || !batch.answers.empty()),
            "Empty edit or reason");
    Edit edit;
    edit.owner_ = owner_;
    edit.head_ = head_;
    edit.reason_ = std::move(batch.reason);
    edit.changes_.reserve(batch.changes.size());
    std::ranges::sort(batch.changes, {}, &Change::id);
    bool topology = false;
    auto remaining = limits_.records - records_.size();
    for (auto &change : batch.changes) {
        checkpoint(stop);
        const auto id = change.id;
        require(edit.changes_.empty() || edit.changes_.back().id != id, "Repeated edit target");
        auto it = records_.find(id);
        const auto old = it == records_.end() ? nullptr : it->second;
        check_change(change, old.get(), it != records_.end(), remaining);
        std::shared_ptr<const Record> next;
        if (change.replacement) {
            auto &r = *change.replacement;
            prepare_record(r, old.get(), id, change.allow_loss);
            check(r, change.overlaps, stop);
            topology |= old ? old->links != r.links : !r.links.empty();
            next = std::make_shared<const Record>(std::move(r));
        } else {
            require(old && change.allow_loss, "Deletion requires explicit intent");
            topology = true;
        }
        edit.changes_.push_back({id, old, std::move(next), change.policy});
    }
    if (topology) {
        graph(edit.changes_, stop);
    }
    std::ranges::sort(batch.answers, {}, &Answer::proposal);
    edit.answers_.reserve(batch.answers.size());
    auto slots = limits_.records - proposals_.size();
    for (auto &a : batch.answers) {
        checkpoint(stop);
        require(edit.answers_.empty() || edit.answers_.back().id != a.proposal,
                "Repeated proposal");
        std::shared_ptr<const Proposal> previous;
        if (a.incoming) {
            require(a.incoming->candidate().id == a.proposal && a.incoming->history().empty(),
                    "Expected a new suggestion with matching identity");
            if (proposals_.contains(a.proposal)) {
                throw Conflict("Proposal ID already used");
            }
            if (!slots) {
                throw std::length_error("Document proposal limit exceeded");
            }
            --slots;
        } else {
            previous = proposals_.at(a.proposal);
        }
        const auto &p = previous ? previous : a.incoming;
        const auto *result = answer_result(*this, schema_->version(), a, edit.changes_);
        auto next = p->decide(a.current, std::move(a.decision), result);
        edit.answers_.push_back(
            {a.proposal, std::move(previous), std::make_shared<const Proposal>(std::move(next))});
    }
    edit.charge(limits_.bytes);
    checkpoint(stop);
    return edit;
}

Edit Document::review(std::uint64_t head, std::vector<ReviewEvent> events,
                      const std::stop_token &stop) const {
    checkpoint(stop);
    if (head != head_) {
        throw Conflict("Stale review head");
    }
    if (events.size() > limits_.records) {
        throw std::length_error("Review batch limit exceeded");
    }
    require(!events.empty(), "Empty review batch");
    std::ranges::sort(events, {}, &ReviewEvent::target);
    Edit edit;
    edit.owner_ = owner_;
    edit.head_ = head;
    edit.reason_ = "review";
    edit.changes_.reserve(events.size());
    for (auto &e : events) {
        checkpoint(stop);
        const auto id = e.target.id;
        require(edit.changes_.empty() || edit.changes_.back().id != id, "Repeated review target");
        auto it = records_.find(id);
        if (it == records_.end() || !it->second || it->second->object.key != e.target) {
            throw Conflict("Stale review target");
        }
        require(!it->second->locked, "Locked review target");
        auto r = std::make_shared<Record>(*it->second);
        if (!r->review) {
            r->review.emplace(e.target);
        }
        r->review->record(std::move(e));
        edit.changes_.push_back({id, it->second, std::move(r), {}});
    }
    edit.charge(limits_.bytes);
    checkpoint(stop);
    return edit;
}

Edit Document::paint(Batch batch, ObjectId id, const mask::Runs &ink, mask::Ink action,
                     mask::TileBudget budget, const std::stop_token &stop) const {
    auto edit = preview(std::move(batch), stop);
    auto it = std::ranges::lower_bound(edit.changes_, id, {}, &Difference::id);
    require(it != edit.changes_.end() && it->id == id && it->before && it->after,
            "Missing stroke owner revision");
    auto patch = mask::preview(mask(id), ink, action, budget, stop);
    require(!patch.changes.empty(), "Stroke changes no cells");
    // The inverse must fit the same replacement budget as the forward edit.
    auto remaining = budget.runs;
    for (const auto &tile : patch.changes) {
        if (const auto *old = mask(id).find(tile.index)) {
            if (old->spans().size() > remaining) {
                throw std::length_error("Undo tile budget exceeded");
            }
            remaining -= old->spans().size();
        }
    }
    edit.stroke_ = Stroke{id, std::move(patch), budget};
    edit.charge(limits_.bytes);
    return edit;
}

void Document::publish(const Edit &edit, std::uint64_t expected, Direction direction,
                       const std::stop_token &stop) {
    checkpoint(stop);
    if (edit.owner_ != owner_ || expected != head_ ||
        (direction == Direction::apply && edit.base() != head_)) {
        throw Conflict("Stale or foreign edit");
    }
    if (head_ == std::numeric_limits<std::uint64_t>::max()) {
        throw std::overflow_error("Document head exhausted");
    }
    require(direction <= Direction::redo, "Invalid publication direction");
    const bool reverse = direction == Direction::undo;
    decltype(records_) fresh;
    for (const auto &d : edit.changes_) {
        checkpoint(stop);
        const auto &want = reverse ? d.after : d.before;
        if (find(d.id) != want.get()) {
            throw Conflict("Edit no longer matches object");
        }
        if (!records_.contains(d.id)) {
            fresh.emplace(d.id, d.after);
        }
    }
    decltype(proposals_) incoming;
    for (const auto &d : edit.answers_) {
        checkpoint(stop);
        const auto &want = reverse ? d.after : d.before;
        const auto it = proposals_.find(d.id);
        if (it == proposals_.end() ? bool(want) : it->second != want) {
            throw Conflict("Proposal has changed");
        }
        if (!want) {
            // An intervening edit may have consumed the slot freed by undo.
            if (incoming.size() >= limits_.records - proposals_.size()) {
                throw std::length_error("Document proposal limit exceeded");
            }
            incoming.emplace(d.id, d.after);
        }
    }
    checkpoint(stop);
    // mask::apply stages all affected tiles atomically. After this last
    // fallible step only node transfers and shared handle assignments remain.
    if (auto stroke = edit.stroke()) {
        mask::apply(masks_.at(stroke->id), stroke->patch, stroke->budget, reverse, stop);
    }
    records_.merge(fresh);
    proposals_.merge(incoming);
    for (const auto &d : edit.changes_) {
        records_.find(d.id)->second = reverse ? d.before : d.after;
    }
    for (const auto &d : edit.answers_) {
        if (d.before) {
            proposals_.find(d.id)->second = reverse ? d.before : d.after;
        } else if (reverse) {
            proposals_.erase(d.id);
        }
    }
    ++head_;
}

mask::Labels split(const Region &source, mask::Connectivity connectivity, mask::LabelBudget budget,
                   const std::stop_token &stop) {
    return mask::Labels(source.cells, connectivity, budget, stop);
}

mask::Runs merge(const Region &region, const Region &b, std::size_t max_runs,
                 const std::stop_token &stop) {
    require(region.kind == b.kind, "Incompatible masks");
    return mask::combine(region.cells, b.cells, mask::Op::unite, max_runs, stop);
}

} // namespace didpix::ann
