#include <didpix/apps/evaluator/pose.hpp>

#include <algorithm>
#include <cmath>

namespace didpix::apps::evaluator {

namespace {

void validate(const Roster &roster, auto subjects, size_t width, data::Limits limits) {
    limits.check(subjects.size());
    limits.emit(subjects.size());
    size_t bytes = 0;
    limits.charge(bytes, subjects.size(), sizeof(Subject) + width);
    std::vector<Subject> ids;
    ids.reserve(subjects.size());
    for (auto &row : subjects) {
        limits.check();
        (void)roster.id(row.subject.sample);
        ids.push_back(row.subject);
    }
    std::ranges::sort(ids);
    if (std::ranges::adjacent_find(ids) != ids.end()) {
        throw std::invalid_argument("Duplicate pose subject");
    }
}

Poses measure(const Roster &roster, auto subjects, std::optional<geo::Frame> frame,
              double tolerance, data::Limits limits, auto score) {
    if (!std::isfinite(tolerance) || tolerance < 0) {
        throw std::invalid_argument("Invalid joint tolerance");
    }
    validate(roster, subjects, sizeof(JointScore), limits);
    Poses out{};
    out.frame = frame;
    out.subjects.reserve(subjects.size());
    long double hits = 0, distance = 0;
    size_t count = 0;
    for (auto &row : subjects) {
        limits.check();
        if (row.joints.size() > limits.rows - count) {
            throw std::length_error("Joint limit");
        }
        count += row.joints.size();
        auto r = score(row.joints);
        out.eligible += r.eligible;
        out.paired += r.paired;
        if (r.eligible) {
            hits += std::round(static_cast<long double>(r.eligible) * *r.pck.value);
        }
        if (r.paired) {
            distance += static_cast<long double>(r.paired) * *r.mean_distance.value;
        }
        out.subjects.push_back({row.subject, r});
    }
    out.coverage = eval::ratio(out.paired, out.eligible, eval::Missing::no_references);
    out.pck = eval::ratio(hits, out.eligible, eval::Missing::no_references);
    out.mean_distance = eval::ratio(distance, out.paired, eval::Missing::no_matches);
    return out;
}

} // namespace

Poses pose(const Roster &r, std::span<const Landmarks<geo::Point2>> rows, double tolerance,
           bool occluded, data::Limits limits) {
    return measure(r, rows, {}, tolerance, limits,
                   [&](auto joints) { return eval::landmarks(joints, tolerance, occluded); });
}

Poses pose(const Roster &r, std::span<const Landmarks<geo::Point3>> rows, geo::Frame frame,
           double tolerance, bool occluded, data::Limits limits) {
    return measure(r, rows, frame, tolerance, limits, [&](auto joints) {
        return eval::landmarks(joints, frame, tolerance, occluded).report;
    });
}

std::vector<PoseError> rigid(const Roster &r, std::span<const Transform> rows,
                             data::Limits limits) {
    validate(r, rows, sizeof(PoseError), limits);
    std::vector<PoseError> result;
    result.reserve(rows.size());
    for (auto &row : rows) {
        limits.check();
        result.push_back({row.subject, row.truth.source(), row.truth.target(),
                          eval::residual(row.prediction, row.truth)});
    }
    return result;
}

} // namespace didpix::apps::evaluator
