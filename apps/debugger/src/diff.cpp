#include "rows.hpp"

#include <algorithm>

namespace didpix::apps::debugger {

namespace {
bool same(const ann::Geometry &a, const ann::Geometry &b) {
    if (a.index() != b.index()) {
        return false;
    }
    return std::visit(
        [&](auto &x) {
            using T = std::decay_t<decltype(x)>;
            auto &y = std::get<T>(b);
            if constexpr (std::is_same_v<T, ann::Joints2> || std::is_same_v<T, ann::Joints3>) {
                return std::ranges::equal(
                    x, y, [](auto &l, auto &r) { return l.id == r.id && l.point == r.point; });
            } else if constexpr (std::is_same_v<T, ann::Selection>) {
                return x.kind == y.kind && x.ids == y.ids;
            } else if constexpr (std::is_same_v<T, ann::Region>) {
                return x.kind == y.kind && x.segment == y.segment && x.cells == y.cells;
            } else if constexpr (std::is_same_v<T, geo::Cuboid>) {
                return x.center == y.center && x.size == y.size &&
                       x.rotation.quaternion() == y.rotation.quaternion();
            } else if constexpr (std::is_same_v<T, geo::Pose>) {
                return x.source() == y.source() && x.target() == y.target() &&
                       x.rotation().quaternion() == y.rotation().quaternion() &&
                       x.translation() == y.translation();
            } else {
                return x == y;
            }
        },
        a);
}

bool label(const Label &a, const Label &b) {
    auto &x = a.shape;
    auto &y = b.shape;
    return a.source == b.source && a.category == b.category && x.id == y.id &&
           x.object == y.object && x.version == y.version && x.space == y.space &&
           same(x.geometry, y.geometry);
}

bool placement(const std::optional<pipe::Placement> &a, const std::optional<pipe::Placement> &b) {
    if (!a || !b) {
        return bool(a) == bool(b);
    }
    return a->input.width == b->input.width && a->input.height == b->input.height &&
           a->output.width == b->output.width && a->output.height == b->output.height &&
           a->map.matrix() == b->map.matrix() && a->loss == b->loss && a->source == b->source &&
           a->target == b->target;
}

void decisions(Difference &d, std::span<const pipe::ChangeRecord> actual,
               std::span<const pipe::ChangeRecord> reference) {
    d.incomplete |= actual.size() != reference.size();
    for (size_t i = 0; i < std::min(actual.size(), reference.size()); ++i) {
        auto &x = actual[i];
        auto &y = reference[i];
        if (x.object != y.object || x.change == pipe::Change::unknown ||
            y.change == pipe::Change::unknown) {
            d.incomplete = true;
            continue;
        }
        d.incomplete |= x.visibility.has_value() != y.visibility.has_value() ||
                        x.policy.has_value() != y.policy.has_value() ||
                        x.reason.empty() != y.reason.empty();
        d.decisions |= x.change != y.change ||
                       (x.visibility && y.visibility && x.visibility != y.visibility) ||
                       (x.policy && y.policy && x.policy != y.policy) ||
                       (!x.reason.empty() && !y.reason.empty() && x.reason != y.reason);
    }
}
} // namespace

Difference diff(const Timeline &a, Port left, const Timeline &b, Port right,
                tensor::Tolerance tolerance, std::stop_token stop) {
    if (stop.stop_requested()) {
        throw data::Cancelled();
    }
    auto i = a.find(left), j = b.find(right);
    if (!i || !j) {
        return {.incomplete = true};
    }
    return diff_rows(a, *i, b, *j, tolerance, stop);
}

Difference diff_rows(const Timeline &a, size_t i, const Timeline &b, size_t j,
                     tensor::Tolerance tolerance, const std::stop_token &stop) {
    auto &x = a.entry(i).event;
    auto &y = b.entry(j).event;
    auto &u = a.context(i);
    auto &v = b.context(j);
    Difference d;
    // Missing metadata cannot establish a semantic difference.
    bool typed = !x.dtype.empty() && !y.dtype.empty();
    d.layout = (typed && (x.shape != y.shape || x.dtype != y.dtype)) ||
               (!u.axes.empty() && !v.axes.empty() && u.axes != v.axes) ||
               (u.format && v.format && u.format != v.format);
    d.coordinates = (!u.unit.empty() && !v.unit.empty() && u.unit != v.unit) ||
                    (u.frame && v.frame && u.frame != v.frame) ||
                    (x.placement && y.placement && !placement(x.placement, y.placement));
    d.counts = u.objects && v.objects && u.objects != v.objects;
    d.incomplete = x.gap || y.gap || x.dtype.empty() != y.dtype.empty() ||
                   u.axes.empty() != v.axes.empty() || u.unit.empty() != v.unit.empty() ||
                   u.format.has_value() != v.format.has_value() ||
                   u.frame.has_value() != v.frame.has_value() ||
                   x.placement.has_value() != y.placement.has_value() ||
                   u.objects.has_value() != v.objects.has_value() ||
                   u.labels.has_value() != v.labels.has_value();
    decisions(d, x.changes, y.changes);
    bool snapshots = u.labels && v.labels;
    if (snapshots) {
        d.labels = !std::ranges::equal(*u.labels, *v.labels, label);
    }
    auto actual = a.view(i), reference = b.view(j);
    if (actual && reference && x.shape == y.shape && u.axes == v.axes) {
        d.values = tensor::compare(*actual, *reference, tolerance, stop);
    } else if ((!actual || !reference) && (!snapshots || !x.dtype.empty() || !y.dtype.empty())) {
        d.incomplete = true;
    }
    if (d.layout || d.coordinates || d.decisions || d.labels || d.counts ||
        (d.values && d.values->mismatches)) {
        d.result = Match::different;
    } else if (!d.incomplete) {
        d.result = Match::equal;
    }
    return d;
}

} // namespace didpix::apps::debugger
