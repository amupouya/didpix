#include <didpix/apps/autolabel/decide.hpp>
#include <set>
#include <algorithm>
#include <stdexcept>

namespace didpix::apps::autolabel {
namespace {
bool matches(const ann::Candidate &a, const ann::Candidate &b) {
    return a.context == b.context && a.identity == b.identity && a.payload == b.payload &&
           a.confidence == b.confidence;
}

struct Group {
    Source source;
    std::vector<ann::Attachment> shapes;
};

using Layers = std::map<std::pair<uint64_t, uint64_t>, Group>;

void collect(Layers &layers, const Source &source, const ann::Record &result) {
    for (const auto &bound : result.shapes) {
        const auto &a = bound.get();
        const auto *mask = std::get_if<ann::Region>(&a.geometry);
        if (mask && mask->kind == ann::MaskKind::panoptic) {
            auto key = std::pair{result.object.sample, a.space.resource};
            layers.try_emplace(key, Group{source, {}}).first->second.shapes.push_back(a);
        }
    }
}

void check_layers(const Layers &layers, Document doc, const std::set<ann::ObjectId> &changed,
                  std::stop_token stop) {
    if (layers.empty()) {
        return;
    }
    if (!doc.layer) {
        throw std::invalid_argument("Panoptic coverage evidence required");
    }
    std::vector<ann::ObjectId> ids(changed.begin(), changed.end());
    for (const auto &[key, group] : layers) {
        auto existing = doc.layer(group.source, ids);
        existing.insert(existing.end(), group.shapes.begin(), group.shapes.end());
        ann::validate_layer(existing, doc.max_runs, stop);
    }
}

std::optional<Issue> prepare(Choice &choice, const Evidence &e, Document doc,
                             std::set<ann::ObjectId> &changed, Layers &layers, ann::Batch &batch) {
    const auto &c = e.candidate();
    const auto state = choice.decision.state;
    const bool corrected = state == ann::Disposition::edited;
    const bool accept = state == ann::Disposition::accepted || corrected;
    if (corrected != choice.correction.has_value() || (!corrected && choice.allow_loss)) {
        return Issue::invalid;
    }
    if (choice.resume_deferred && disposition(e, doc.records) != ann::Disposition::deferred) {
        return Issue::stale;
    }
    ann::Answer answer{c.id,
                       c.context,
                       std::move(choice.decision),
                       {},
                       choice.resume_deferred ? nullptr : e.proposal()};
    if (accept) {
        const auto payload = e.payload();
        if (!payload) {
            return Issue::unresolved;
        }
        const auto &original = payload->record();
        auto result = corrected ? std::move(*choice.correction) : original;
        if (result.object.key != original.object.key || result.object.sample != c.context.sample ||
            result.object.schema != c.context.schema || result.locked || result.review) {
            return Issue::invalid;
        }
        const auto id = result.object.key.id;
        if (!changed.insert(id).second) {
            return Issue::duplicate;
        }
        std::optional<uint64_t> expected;
        if (c.context.target) {
            auto old = doc.records.find(id);
            if (!old || old->object.key != c.context.target) {
                return Issue::stale;
            }
            if (old->locked) {
                return Issue::locked;
            }
            expected = old->object.key.version;
            // Accepting an extension preserves unrelated human labels, shapes and links.
            if (!corrected) {
                if (result.track) {
                    result.shapes = old->shapes;
                    result.object.labels = old->object.labels;
                    result.object.subject = old->object.subject;
                } else {
                    result.track = old->track;
                }
                result.views = old->views;
                result.links = old->links;
                result.object.crowd = old->object.crowd;
                result.object.source = old->object.source;
            }
        }
        result.object.origin = ann::Origin::human;
        result.object.layer = ann::Layer::annotation;
        collect(layers, e.ticket().pin.source, result);
        batch.changes.push_back(
            {id, expected, std::move(result), choice.allow_loss, std::move(choice.overlaps)});
        answer.result = id;
    }
    batch.answers.push_back(std::move(answer));
    return {};
}
} // namespace

ann::Disposition disposition(const Evidence &e, const ann::Document &doc) {
    try {
        const auto &p = doc.proposal(e.candidate().id);
        if (!matches(e.candidate(), p.candidate())) {
            throw ann::Conflict("Inconsistent proposal ID");
        }
        return p.state();
    } catch (const std::out_of_range &) {
        return ann::Disposition::suggested;
    }
}

Preview preview(const Inbox &box, Document doc, uint64_t head, std::vector<Choice> choices,
                const Live &live, std::stop_token stop) {
    if (choices.empty()) {
        throw std::invalid_argument("No decisions");
    }
    Preview out;
    ann::Batch batch{head, "Review model suggestions"};
    batch.answers.reserve(choices.size());
    std::set<ann::ObjectId> changed;
    std::set<uint64_t> selected;
    Layers layers;
    auto conflict = [&](Id id, Issue issue, std::string detail = {}) {
        out.conflicts_.push_back({id, issue, std::move(detail)});
    };
    try {
        for (auto &choice : choices) {
            if (stop.stop_requested()) {
                throw std::runtime_error("Preview cancelled");
            }
            const auto id = choice.id;
            if (id.dataset != doc.dataset || id.document != doc.id) {
                conflict(id, Issue::foreign);
                continue;
            }
            if (!selected.insert(id.proposal).second) {
                conflict(id, Issue::duplicate);
                continue;
            }
            auto item = box.find(id);
            if (!item) {
                conflict(id, Issue::missing);
                continue;
            }
            const auto ticket = item->ticket();
            if (!fresh(ticket, live)) {
                conflict(id, Issue::stale);
                continue;
            }
            item = box.find(id);
            if (!item || item->ticket() != ticket) {
                conflict(id, Issue::stale);
                continue;
            }
            if (auto issue = prepare(choice, *item, doc, changed, layers, batch)) {
                conflict(id, *issue);
            } else {
                out.sources_.push_back(ticket);
            }
        }
        if (!out.conflicts_.empty()) {
            return out;
        }
        check_layers(layers, doc, changed, stop);
        out.edit_ = doc.records.preview(std::move(batch), stop);
    } catch (const ann::Conflict &e) {
        conflict({}, Issue::stale, e.what());
    } catch (const std::length_error &e) {
        conflict({}, Issue::limit, e.what());
    } catch (const std::invalid_argument &e) {
        conflict({}, Issue::invalid, e.what());
    }
    return out;
}

void Preview::apply(Document doc, const Live &live, std::stop_token stop) const {
    if (!edit_) {
        throw ann::Conflict("Preview contains unresolved conflicts");
    }
    for (const auto &ticket : sources_) {
        if (ticket.pin.source.snapshot.id != doc.dataset || ticket.pin.source.document != doc.id ||
            !fresh(ticket, live)) {
            throw ann::Conflict("Stale decision source");
        }
    }
    doc.records.publish(*edit_, edit_->base(), ann::Direction::apply, stop);
}
} // namespace didpix::apps::autolabel
