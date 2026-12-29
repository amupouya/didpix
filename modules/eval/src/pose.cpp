#include <didpix/eval/pose.hpp>

#include <cmath>
#include <stdexcept>
#include <unordered_set>

namespace didpix::eval {
namespace {
JointReport measure(auto points, double scale, double tolerance, bool occluded) {
    if (!std::isfinite(tolerance) || tolerance < 0) {
        throw std::invalid_argument("Invalid landmark tolerance");
    }
    JointReport r{};
    r.include_occluded = occluded;
    r.tolerance = tolerance;
    long double sum = 0, worst = -1;
    size_t hits = 0;
    std::unordered_set<Id> seen;
    for (const auto &j : points) {
        if (!seen.insert(j.id).second || j.visibility < Visibility::visible ||
            j.visibility > Visibility::unknown) {
            throw std::invalid_argument("Ambiguous joint observation");
        }
        if (j.visibility == Visibility::unknown ||
            (!occluded && j.visibility == Visibility::occluded)) {
            continue;
        }
        ++r.eligible;
        if (!j.predicted) {
            (void)geo::distance(j.truth, j.truth);
            continue;
        }
        ++r.paired;
        auto d = geo::distance(j.truth, *j.predicted) * scale;
        sum += d;
        if (d <= tolerance) {
            ++hits;
        }
        if (d > worst) {
            worst = d;
            r.worst = j.id;
        }
    }
    r.coverage = ratio(r.paired, r.eligible, Missing::no_references);
    r.mean_distance = ratio(sum, r.paired, Missing::no_matches);
    r.pck = ratio(hits, r.eligible, Missing::no_references);
    return r;
}
} // namespace

JointReport landmarks(std::span<const Joint<geo::Point2>> points, double tolerance, bool occluded) {
    return measure(points, 1, tolerance, occluded);
}

SpatialJoints landmarks(std::span<const Joint<geo::Point3>> points, geo::Frame frame,
                        double tolerance, bool occluded) {
    (void)geo::Pose(frame, frame);
    return {frame, measure(points, frame.meters_per_unit, tolerance, occluded)};
}

Residual residual(const geo::Pose &a, const geo::Pose &b) {
    if (a.source() != b.source() || a.target() != b.target()) {
        throw std::invalid_argument("Pose frame mismatch");
    }
    auto x = a.translation(), y = b.translation();
    auto q = geo::then(a.rotation(), geo::inverse(b.rotation())).quaternion();
    double d = std::hypot(x.x - y.x, x.y - y.y, x.z - y.z);
    if (!std::isfinite(d)) {
        throw std::range_error("Pose distance overflow");
    }
    // The absolute scalar part treats q and -q as the same rotation.
    return {d, 2 * std::atan2(std::hypot(q[1], q[2], q[3]), std::abs(q[0]))};
}
} // namespace didpix::eval
