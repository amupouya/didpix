#include <didpix/apps/evaluator/evidence.hpp>

#include <algorithm>
#include <cmath>

namespace didpix::apps::evaluator {

namespace {

void check_region(const Region &region, const Protocol &policy) {
    switch (policy.geometry) {
    case Geometry::box:
        if (auto b = std::get_if<geo::XYXY>(&region); b && b->x2 > b->x1 && b->y2 > b->y1 &&
                                                      std::isfinite(b->x2 - b->x1) &&
                                                      std::isfinite(b->y2 - b->y1)) {
            return;
        }
        break;
    case Geometry::rotated:
        if (auto b = std::get_if<geo::OBB>(&region);
            b && b->w > 0 && b->h > 0 && std::isfinite(b->w * b->h) && std::isfinite(b->cx) &&
            std::isfinite(b->cy) && std::isfinite(b->angle)) {
            return;
        }
        break;
    case Geometry::polygon:
        if (auto p = std::get_if<geo::Polys>(&region); p && !p->empty()) {
            // Validate topology even for objects that will have no candidate pair.
            (void)eval::similarity(*p, *p);
            return;
        }
        break;
    case Geometry::mask:
    case Geometry::voxels:
        if (auto m = std::get_if<mask::Runs>(&region);
            m && !m->spans().empty() &&
            (policy.geometry == Geometry::voxels || m->shape().depth == 1)) {
            return;
        }
        break;
    case Geometry::volume:
    case Geometry::bird_eye:
        if (auto s = std::get_if<eval::Solid>(&region); s && s->frame == policy.frame) {
            auto [x, y, z] = s->box.size;
            auto c = s->box.center;
            if (x > 0 && y > 0 && z > 0 && std::isfinite(x * y * z) && std::isfinite(c.x) &&
                std::isfinite(c.y) && std::isfinite(c.z)) {
                return;
            }
        }
        break;
    }
    throw std::invalid_argument("Region incompatible with evaluation protocol");
}

eval::Prediction make_row(eval::Key key, const Prediction &p) {
    eval::check_unit(p.score);
    return {key, p.object.label, p.score};
}

eval::Truth make_row(eval::Key key, const Reference &r) {
    if (r.use < eval::Use::regular || r.use > eval::Use::crowd) {
        throw std::invalid_argument("Unknown reference policy");
    }
    return {key, r.object.label, r.use};
}

template <class Row, class Saved>
std::vector<Row> prepare(const Roster &roster, const Protocol &policy, const Saved &saved,
                         data::Limits limits) {
    limits.check(saved.rows.size());
    limits.check(saved.coverage.size());
    if (saved.coverage.size() != roster.size()) {
        throw std::invalid_argument("Incomplete evaluation coverage");
    }
    size_t bytes = 0;
    limits.charge(bytes, roster.size(), 1);
    limits.charge(bytes, saved.rows.size(), sizeof(Row) + sizeof(eval::Key));
    std::vector<bool> seen(roster.size());
    for (auto ref : saved.coverage) {
        limits.check();
        auto i = roster.id(ref);
        if (seen[i]) {
            throw std::invalid_argument("Duplicate covered sample");
        }
        seen[i] = true;
    }
    std::vector<Row> rows;
    std::vector<eval::Key> keys;
    rows.reserve(saved.rows.size());
    keys.reserve(saved.rows.size());
    for (auto &item : saved.rows) {
        limits.check();
        auto &o = item.object;
        if (!policy.accepts(o.label) || (o.size && (!std::isfinite(*o.size) || *o.size < 0))) {
            throw std::invalid_argument("Unknown class or invalid size");
        }
        if (auto mask = std::get_if<mask::Runs>(&o.region)) {
            limits.charge(bytes, mask->spans().size(), sizeof(mask::Run));
        } else if (auto polygons = std::get_if<geo::Polys>(&o.region)) {
            for (auto &poly : *polygons) {
                limits.check();
                limits.charge(bytes, poly.shell.size(), sizeof(geo::Point2));
                for (auto &hole : poly.holes) {
                    limits.charge(bytes, hole.size(), sizeof(geo::Point2));
                }
            }
        }
        check_region(o.region, policy);
        auto key = eval::Key{roster.id(o.sample), o.id};
        keys.push_back(key);
        rows.push_back(make_row(key, item));
    }
    if (!std::ranges::is_sorted(keys)) {
        std::ranges::sort(keys);
    }
    if (std::ranges::adjacent_find(keys) != keys.end()) {
        throw std::invalid_argument("Duplicate evaluation object");
    }
    return rows;
}

} // namespace

struct Evidence::Context {
    Roster roster;
    Protocol policy;
};

struct Evidence::Model {
    Predictions saved;
    std::vector<eval::Prediction> rows;

    Model(const Context &c, Predictions input, data::Limits limits)
        : saved(std::move(input)),
          rows(prepare<eval::Prediction>(c.roster, c.policy, saved, limits)) {}
};

struct Evidence::Truth {
    Labels saved;
    std::vector<eval::Truth> rows;

    Truth(const Context &c, Labels input, data::Limits limits)
        : saved(std::move(input)), rows(prepare<eval::Truth>(c.roster, c.policy, saved, limits)) {}
};

Evidence::Evidence(Roster roster, Protocol protocol, Predictions predictions, Labels labels,
                   data::Limits limits) {
    protocol.validate();
    context_ = std::make_shared<const Context>(std::move(roster), std::move(protocol));
    model_ = std::make_shared<const Model>(*context_, std::move(predictions), limits);
    truth_ = std::make_shared<const Truth>(*context_, std::move(labels), limits);
}

Evidence Evidence::relabel(Labels input, data::Limits limits) const {
    if (input.version == labels().version) {
        throw std::invalid_argument("Expected a new label version");
    }
    auto next = *this;
    next.truth_ = std::make_shared<const Truth>(*context_, std::move(input), limits);
    return next;
}

Evidence Evidence::repredict(Predictions input, data::Limits limits) const {
    if (input.version == model().version) {
        throw std::invalid_argument("Expected a new model run");
    }
    auto next = *this;
    next.model_ = std::make_shared<const Model>(*context_, std::move(input), limits);
    return next;
}

const Roster &Evidence::roster() const & noexcept {
    return context_->roster;
}

const Protocol &Evidence::protocol() const & noexcept {
    return context_->policy;
}

const Predictions &Evidence::model() const & noexcept {
    return model_->saved;
}

const Labels &Evidence::labels() const & noexcept {
    return truth_->saved;
}

std::span<const eval::Prediction> Evidence::predictions() const & noexcept {
    return model_->rows;
}

std::span<const eval::Truth> Evidence::references() const & noexcept {
    return truth_->rows;
}

double Evidence::similarity(size_t i, size_t j, std::stop_token stop) const {
    auto &a = model().rows.at(i).object;
    auto &r = labels().rows.at(j);
    if (a.sample != r.object.sample) {
        throw std::invalid_argument("Cross-sample overlap");
    }
    return std::visit(
        [&](const auto &left) {
            using T = std::decay_t<decltype(left)>;
            auto &right = std::get<T>(r.object.region);
            if constexpr (std::is_same_v<T, eval::Solid>) {
                auto projection = protocol().geometry == Geometry::volume
                                      ? eval::Projection::volume
                                      : eval::Projection::bird_eye;
                return eval::similarity(left, right, projection, r.use);
            } else if constexpr (std::is_same_v<T, mask::Runs>) {
                return eval::similarity(left, right, r.use, stop);
            } else {
                return eval::similarity(left, right, r.use);
            }
        },
        a.region);
}

} // namespace didpix::apps::evaluator
