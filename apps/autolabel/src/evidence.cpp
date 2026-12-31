#include <didpix/apps/autolabel/evidence.hpp>
#include <cmath>
#include <stdexcept>

namespace didpix::apps::autolabel {
void validate(const Ticket &ticket) {
    if (!ticket.profile) {
        throw std::invalid_argument("Missing prediction profile");
    }
    const auto &s = ticket.pin.source;
    const auto &c = ticket.pin.context;
    const auto &p = ticket.profile->spec();
    const auto &subject = s.subject;
    if (s.snapshot.id != subject.sample.key.dataset || c.sample != subject.sample.key.id ||
        c.snapshot != s.snapshot.revision || c.resource != s.asset.id || c.model != p.model ||
        c.mapping != p.mapping || c.config != p.config ||
        c.schema != ticket.profile->classes().version() ||
        (subject.role && *subject.role != s.role) ||
        (subject.object &&
         (subject.object->document != s.document || subject.object->object != c.target)) ||
        (!subject.object && c.target) || (s.tick && !s.timebase)) {
        throw std::invalid_argument("Inconsistent source or model identity");
    }
}

bool fresh(const Ticket &t, const Live &live) {
    return live && live(t.slot) == t.pin;
}

Evidence::Evidence(const Ticket &ticket, std::shared_ptr<const ann::Proposal> opaque,
                   Provenance origin)
    : ticket_(ticket), origin_(std::move(origin)), proposal_(std::move(opaque)) {
    validate(ticket);
    if (!proposal_ || candidate().context != ticket.pin.context ||
        proposal_->state() != ann::Disposition::suggested ||
        (origin_.raw && !std::isfinite(*origin_.raw))) {
        throw std::invalid_argument("Invalid or stale proposal");
    }
    data::Limits limits{.bytes = ticket.profile->spec().limits.output};
    limits.charge(bytes_, 1, sizeof(Evidence) + sizeof(ann::Proposal) + sizeof(ann::Candidate));
    limits.charge(bytes_, candidate().identity.size(), 1);
    limits.charge(bytes_, origin_.tiles.size(), sizeof(uint64_t));
    for (const auto &flag : origin_.flags) {
        limits.charge(bytes_, 1, sizeof(std::string) + flag.size());
    }
}

namespace {
bool matches(Task task, const ann::Geometry &g) {
    switch (task) {
    case Task::detect:
        return std::holds_alternative<geo::XYXY>(g) || std::holds_alternative<geo::OBB>(g) ||
               std::holds_alternative<geo::Polys>(g);
    case Task::masks:
    case Task::refine:
        return std::holds_alternative<geo::Polys>(g) ||
               (std::holds_alternative<ann::Region>(g) &&
                std::get<ann::Region>(g).kind != ann::MaskKind::volume);
    case Task::voxels:
        return std::holds_alternative<ann::Region>(g) &&
               std::get<ann::Region>(g).kind == ann::MaskKind::volume;
    case Task::pose2:
        return std::holds_alternative<ann::Joints2>(g);
    case Task::pose3:
        return std::holds_alternative<ann::Joints3>(g);
    case Task::cuboids:
        return std::holds_alternative<geo::Cuboid>(g);
    case Task::elements:
        return std::holds_alternative<ann::Selection>(g);
    default:
        return false;
    }
}
} // namespace

Evidence::Evidence(const Ticket &t, std::shared_ptr<const predict::Payload> payload,
                   Provenance origin)
    : Evidence(t, payload ? payload->proposal() : nullptr, std::move(origin)) {
    const auto &r = payload->record();
    const auto task = t.profile->spec().task;
    if ((task == Task::classify) != (r.object.subject == ann::Subject::sample) ||
        (task == Task::track) != bool(r.track) ||
        (task != Task::classify && !r.track && r.shapes.empty())) {
        throw std::invalid_argument("Unexpected prediction subject");
    }
    for (const auto &a : r.shapes) {
        const auto &shape = a.get();
        if (!matches(task, shape.geometry) ||
            (shape.space.view && shape.space.view != t.pin.source.sensor) ||
            (shape.space.calibration &&
             (!t.pin.source.calibration ||
              *shape.space.calibration != t.pin.source.calibration->revision))) {
            throw std::invalid_argument("Unexpected geometry or calibration");
        }
    }
    for (auto score : payload->scores()) {
        auto mapped = t.profile->classes().resolve(score.channel, score.value);
        if (!mapped || mapped->label != score.label) {
            throw std::invalid_argument("Unmapped prediction");
        }
    }
    // A conservative logical charge covers the retained typed geometry in addition to
    // canonical evidence. Variable-size shape and score data are charged independently.
    data::Limits limit{.bytes = t.profile->spec().limits.output};
    limit.charge(bytes_, 1, sizeof(predict::Payload) + sizeof(ann::Record));
    limit.charge(bytes_, candidate().identity.size(), 2);
    limit.charge(bytes_, r.shapes.size(), sizeof(ann::Attachment) + sizeof(ann::BoundShape));
    limit.charge(bytes_, r.object.labels.size(), sizeof(ann::Label) + sizeof(predict::Score));
    if (r.track) {
        limit.charge(bytes_, r.track->keys().size(),
                     sizeof(ann::Keyframe) + sizeof(ann::Attachment));
    }
    payload_ = std::move(payload);
}

Delivery propose(const Ticket &t, std::vector<predict::Observation> rows, const Live &live,
                 std::stop_token stop) {
    validate(t);
    if (!fresh(t, live) || stop.stop_requested()) {
        throw std::runtime_error("Obsolete observations");
    }
    const auto &limits = t.profile->spec().limits;
    if (rows.size() > limits.candidates) {
        throw std::length_error("Candidate limit");
    }
    auto left = limits.output;
    Delivery out{t, {}};
    out.items.reserve(rows.size());
    for (auto &row : rows) {
        auto payload = std::make_shared<const predict::Payload>(
            t.pin.context, t.pin.context, t.profile->classes(), std::move(row), left, stop);
        out.items.emplace_back(t, std::move(payload), Provenance{out.items.size()});
        if (out.items.back().bytes() > left) {
            throw std::length_error("Evidence budget");
        }
        left -= out.items.back().bytes();
    }
    return out;
}

Delivery restore(const Ticket &ticket, std::span<const predict::Suggestion> items,
                 std::span<const Destination> ids, const ann::ShapeSource &source,
                 std::stop_token stop) {
    validate(ticket);
    const auto &pin = ticket.pin;
    const auto &s = pin.source;
    if (items.size() != ids.size()) {
        throw std::invalid_argument("Incomplete destination mapping");
    }
    if (items.size() > ticket.profile->spec().limits.candidates) {
        throw std::length_error("Candidate limit");
    }
    predict::FrameRef frame{s.asset.id, s.asset.revision, s.frame.value_or(0), s.tick};
    Delivery result{ticket, {}};
    result.items.reserve(items.size());
    size_t left = ticket.profile->spec().limits.output;
    for (size_t i = 0; i < items.size(); ++i) {
        const auto &id = ids[i];
        auto payload = std::make_shared<const predict::Payload>(
            items[i], pin.context, frame, id.payload, id.object, id.shape, source, stop);
        result.items.emplace_back(ticket, std::move(payload),
                                  Provenance{items[i].row, {items[i].tile}});
        if (result.items.back().bytes() > left) {
            throw std::length_error("Retained output limit");
        }
        left -= result.items.back().bytes();
    }
    return result;
}
} // namespace didpix::apps::autolabel
