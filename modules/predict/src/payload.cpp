#include <didpix/predict/payload.hpp>

#include <bit>
#include <stdexcept>
#include <unordered_set>

namespace didpix::predict {
namespace {
void require(bool ok, const char *why) {
    if (!ok) {
        throw std::invalid_argument(why);
    }
}

void target(const ann::Context &c, ann::ObjectKey key) {
    require(!c.target || (c.target->id == key.id && c.target->version < key.version),
            "Wrong prediction target");
}

// V2 identifies equal predictions. Include source semantics and field
// boundaries. Exclude delivery IDs, newly allocated object IDs and transient run order.
class Identity {
public:
    Identity(size_t limit, std::stop_token stop) : limit_(limit), stop_(stop) { word(2); }

    void word(uint64_t value) {
        if (limit_ - bytes_.size() < 8) {
            throw std::length_error("Typed prediction evidence limit");
        }
        if ((bytes_.size() & 16383) == 0) {
            tensor::checkpoint(stop_);
        }
        for (unsigned shift = 0; shift < 64; shift += 8) {
            bytes_.push_back(char((value >> shift) & 255));
        }
    }

    std::string finish() && { return std::move(bytes_); }

    void attachment(const ann::Attachment &a) {
        const auto &s = a.space;
        word(s.resource);
        word(uint64_t(s.kind));
        word(s.view.has_value());
        if (s.view) {
            word(s.view->scene);
            word(s.view->sensor);
            word(s.view->sample);
        }
        word(s.calibration.has_value());
        if (s.calibration) {
            word(*s.calibration);
        }
        word(s.frame.has_value());
        if (s.frame) {
            word(s.frame->id);
            number(s.frame->meters_per_unit);
            word(uint64_t(s.frame->hand));
        }
        word(a.geometry.index());
        std::visit([&](const auto &g) { geometry(g); }, a.geometry);
    }

    void track(const ann::Track &t) {
        word(t.id());
        word(t.parents().size());
        for (auto id : t.parents()) {
            word(id);
        }
        word(t.keys().size());
        for (const auto &k : t.keys()) {
            word(k.at.segment);
            word(k.at.time);
            word(k.tick);
            word(uint64_t(k.visibility));
            word(k.locked);
            word(k.generated);
            attachment(*k.shape);
        }
    }

private:
    void number(double value) { word(std::bit_cast<uint64_t>(value == 0 ? 0. : value)); }

    void point(const auto &p) {
        number(p.x);
        number(p.y);
        if constexpr (requires { p.z; }) {
            number(p.z);
        }
    }

    void geometry(const geo::XYXY &b) {
        number(b.x1);
        number(b.y1);
        number(b.x2);
        number(b.y2);
    }

    void geometry(const geo::OBB &b) {
        number(b.cx);
        number(b.cy);
        number(b.w);
        number(b.h);
        number(b.angle);
    }

    void geometry(const ann::Line &line) {
        word(line.size());
        for (auto p : line) {
            point(p);
        }
    }

    void geometry(const geo::Polys &polys) {
        word(polys.size());
        for (const auto &poly : polys) {
            geometry(poly.shell);
            word(poly.holes.size());
            for (const auto &hole : poly.holes) {
                geometry(hole);
            }
        }
    }

    template <class P>
    void geometry(const std::vector<ann::Joint<P>> &joints) {
        word(joints.size());
        for (const auto &j : joints) {
            word(j.id);
            point(j.point);
        }
    }

    void geometry(const geo::Cuboid &box) {
        point(box.center);
        point(box.size);
        for (auto v : box.rotation.quaternion()) {
            number(v);
        }
    }

    void geometry(const ann::Region &r) {
        word(uint64_t(r.kind));
        if (r.segment) {
            word(*r.segment);
        }
        const auto s = r.cells.shape();
        word(s.width);
        word(s.height);
        word(s.depth);
        word(r.cells.spans().size());
        for (auto run : r.cells.spans()) {
            word(run.z);
            word(run.y);
            word(run.x0);
            word(run.x1);
        }
    }

    void geometry(const ann::Selection &s) {
        word(uint64_t(s.kind));
        word(s.ids.size());
        for (auto id : s.ids) {
            word(id);
        }
    }

    void geometry(const geo::Pose &) {
        throw std::domain_error("Rigid frame transforms require a separate interpretation");
    }

    size_t limit_;
    std::stop_token stop_;
    std::string bytes_;
};

ann::Record inferred(const ann::Context &c, ann::ObjectKey key, ann::Subject subject) {
    target(c, key);
    return ann::Record{ann::Object{
        key, c.sample, c.schema, {}, subject, ann::Origin::inferred, ann::Layer::suggestion}};
}

template <class P>
std::vector<ann::Joint<P>> visible(const std::vector<Landmark<P>> &points) {
    std::vector<ann::Joint<P>> result;
    result.reserve(points.size());
    for (const auto &p : points) {
        (void)probability(p.confidence, Activation::probability);
        if (!p.point) {
            throw std::domain_error("Missing landmark needs explicit visibility evidence");
        }
        result.push_back({p.id, *p.point});
    }
    return result;
}
} // namespace

Payload::Payload(const ann::Context &request, const ann::Context &current, const Classes &classes,
                 Observation o, size_t max_bytes, std::stop_token stop) {
    require(request == current && request.schema == classes.version(), "Stale typed proposal");
    tensor::checkpoint(stop);
    if (o.pose) {
        require(o.source.skeleton, "Missing pose skeleton");
        auto joints = std::visit(
            [](const auto &points) -> ann::Geometry { return visible(points); }, o.pose->points);
        o.shapes.push_back({o.pose->shape, o.object, 0, o.source.space, std::move(joints)});
        pose_ = std::move(o.pose);
    }
    require(!o.scores.empty() && o.subject <= ann::Subject::region &&
                (o.subject == ann::Subject::sample || !o.shapes.empty() || o.track),
            "Incomplete typed proposal");
    auto record = inferred(request, o.object, o.subject);
    Identity identity(max_bytes, stop);
    identity.word(uint64_t(o.subject));
    identity.word(o.scores.size());
    std::unordered_set<ann::ClassId> labels;
    for (auto score : o.scores) {
        const auto mapped = classes.resolve(score.channel, score.value);
        require(mapped && mapped->label == score.label && labels.insert(score.label).second,
                "Invalid or duplicate label");
        identity.word(score.label);
        identity.word(score.channel);
        record.object.labels.push_back({score.label, {}, false, score.value});
    }
    identity.word(o.shapes.size());
    ann::validate_layer(o.shapes, max_bytes / sizeof(mask::Run), stop);
    for (auto &a : o.shapes) {
        require(a.object == o.object && a.space.resource == request.resource,
                "Wrong shape owner or resource");
        identity.attachment(a);
        record.shapes.emplace_back(std::move(a), o.source);
    }
    identity.word(bool(o.track));
    if (o.track) {
        require(o.track->object() == o.object.id && !o.track->keys().empty(),
                "Wrong or empty track");
        identity.track(*o.track);
        record.track = std::move(o.track);
    }
    proposal_ = std::make_shared<const ann::Proposal>(ann::Candidate{
        o.proposal, o.payload, request, o.scores.front().value, std::move(identity).finish()});
    scores_ = std::move(o.scores);
    record_ = std::make_shared<const ann::Record>(std::move(record));
}

Payload::Payload(const Suggestion &item, const ann::Context &current, FrameRef frame,
                 uint64_t payload, ann::ObjectKey object, ann::ShapeId shape,
                 const ann::ShapeSource &source, std::stop_token stop) {
    const auto &c = item.proposal.candidate();
    require(c.context == current && c.payload == payload &&
                current.resource == source.space.resource &&
                source.space.kind == ann::SpaceKind::edges,
            "Stale or mismatched region reference");
    const auto &r = resolve_region(item, frame, stop);
    auto record = inferred(current, object, ann::Subject::instance);
    record.object.labels.push_back({r.score.label, {}, false, r.score.value});
    ann::Geometry geometry = r.outline.empty() ? ann::Geometry(r.bounds) : ann::Geometry(r.outline);
    record.shapes.emplace_back(ann::Attachment{shape, object, 0, source.space, std::move(geometry)},
                               source);
    scores_.push_back(item.score);
    proposal_ = std::make_shared<const ann::Proposal>(item.proposal);
    record_ = std::make_shared<const ann::Record>(std::move(record));
}
} // namespace didpix::predict
