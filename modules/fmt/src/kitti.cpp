#include "kitti.hpp"
#include <algorithm>
#include <numbers>

namespace didpix::fmt::kitti {

using namespace detail;

Invalid::Invalid(std::string key, size_t row)
    : std::invalid_argument("Invalid KITTI " + key + " at line " + std::to_string(row)),
      field(std::move(key)), line(row) {}

Profile profile(Mode mode) {
    if (mode != Mode::object && mode != Mode::tracking) {
        throw Invalid("mode");
    }
    Profile result{
        {"kitti", "devkit", "text", "camera", mode == Mode::object ? "object" : "tracking"},
        "pixels, meters, radians",
        "zero-based pixels, bottom center, camera Y down"};
    for (auto &operation : result.operations) {
        operation = {Status::partial,
                     "Camera yaw only. No raw-drive calibration inference.",
                     "KITTI object and tracking devkits, tests/kitti.cpp",
                     {"frame", "track", "truncated", "occluded", "alpha", "bbox", "dimensions",
                      "location", "rotation_y", "score"},
                     {"type", "bbox"}};
    }
    return result;
}

namespace {

void require(bool ok, Text key, size_t line) {
    if (!ok) {
        throw Invalid(std::string(key), line);
    }
}

// The devkit uses -10 for an unavailable angle. It must survive parsing without being wrapped
// into the valid yaw interval.
bool angle(double n) {
    return n == -10 || std::abs(n) <= std::numbers::pi;
}

bool dim(double n) {
    return std::isfinite(n) && (n == -1 || n >= 0);
}

void spatial(const Row &row, size_t line) {
    auto d = row.dimensions;
    require(dim(d.width) && dim(d.height) && dim(d.length) && geo::finite(row.bottom) &&
                angle(row.yaw),
            "spatial fields", line);
}

} // namespace

void Validate::row(const Row &row, size_t line) {
    const bool tracking = file.mode == Mode::tracking;
    require(tracking == row.track.has_value() && (tracking || row.frame == file.id), "file frame",
            line);
    require(!row.label.empty() && row.label.find_first_of(" \t\r\n") == row.label.npos &&
                row.label.find('\0') == row.label.npos,
            "class", line);
    if (tracking) {
        require(*row.track >= 0 || (*row.track == -1 && row.ignored()), "track id", line);
        if (!row.ignored()) {
            require(keys.emplace(row.frame, *row.track).second, "duplicate track frame", line);
        }
    }
    // Tracking uses integer truncation levels. Object files use a fraction.
    const auto t = row.truncated;
    require(t == -1 || (t >= 0 && (tracking ? (t <= 2 && std::trunc(t) == t) : t <= 1)),
            "truncation", line);
    require(row.occluded >= -1 && row.occluded <= 3 && angle(row.alpha), "visibility or alpha",
            line);
    require(geo::validate(row.pixels).issue == geo::BoxIssue::none, "image box", line);
    require(!row.score || std::isfinite(*row.score), "score", line);
    spatial(row, line);
}

std::optional<geo::Cuboid> cuboid(const Row &row) {
    spatial(row, 0);
    auto [height, width, length] = row.dimensions;
    auto center = row.bottom;
    if (row.ignored() || height <= 0 || width <= 0 || length <= 0 || row.yaw == -10 ||
        center.x == -1000 || center.y == -1000 || center.z == -1000) {
        return {};
    }
    // KITTI stores the bottom center in a camera frame whose Y axis points down.
    center.y -= height / 2;
    if (!geo::finite(center)) {
        throw Invalid("center");
    }
    return geo::Cuboid{center, {length, height, width}, geo::axis_angle({0, 1, 0}, row.yaw)};
}

Row replace(Row row, const geo::Cuboid &box) {
    if (row.ignored()) {
        throw Invalid("ignored region");
    }
    auto q = box.rotation.quaternion();
    if (q[1] != 0 || q[3] != 0) {
        throw Invalid("non-yaw rotation");
    }
    auto [length, h, w] = box.size;
    if (!(length > 0 && h > 0 && w > 0)) {
        throw Invalid("dimensions");
    }
    row.dimensions = {h, w, length};
    row.bottom = {box.center.x, box.center.y + h / 2, box.center.z};
    auto x = box.rotation.x_axis();
    row.yaw = std::atan2(-x.z, x.x);
    if (!cuboid(row)) {
        throw Invalid("sentinel collision");
    }
    return row;
}

std::vector<Bound> bind(const Labels &labels, const Calibration &c, ResourceKey expected,
                        unsigned camera, const Limits &limits) {
    poll(limits);
    limit(labels.rows.size() > limits.rows);
    if (c.file != labels.file || c.revision != expected) {
        throw Invalid("calibration identity");
    }
    verify(c, camera);
    Validate validate{labels.file};
    std::vector<Bound> out;
    out.reserve(labels.rows.size());
    for (size_t i = 0; i < labels.rows.size(); ++i) {
        poll(limits);
        auto &row = labels.rows[i];
        validate.row(row, i + 1);
        out.push_back({i, row.frame, cuboid(row)});
    }
    return out;
}

Export check(Labels data, std::optional<Calibration> c, ExportKey key,
             std::span<const Finding> findings, std::span<const Finding> decisions,
             const Limits &limits) {
    poll(limits);
    limit(data.rows.size() > limits.rows);
    if (key.target != profile(data.file.mode).key) {
        throw Invalid("profile");
    }
    const io::Sink dry;
    Output out{limits, dry, nullptr};
    labels(data, out);
    out.flush();
    if (c) {
        if (c->file != data.file ||
            c->revision != ResourceKey{key.resources.id, key.resources.revision}) {
            throw Invalid("calibration revision");
        }
        Output sidecar{limits, dry, nullptr};
        matrices(*c, sidecar);
        sidecar.flush();
    }
    auto plan = fmt::check(std::move(key), findings, decisions, true, 32, {.stop = limits.stop});
    return Export(std::move(data), std::move(c), std::move(plan), limits);
}

uint64_t Export::write(const ExportKey &current, Part part, const io::Sink &sink,
                       uint64_t *accepted) const {
    if (accepted) {
        *accepted = 0;
    }
    plan_.require(current);
    poll(limits_);
    if (!sink) {
        throw Invalid("destination");
    }
    Output out{limits_, sink, accepted};
    if (part == Part::labels) {
        labels(data_, out);
    } else if (part == Part::calibration && calibration_) {
        matrices(*calibration_, out);
    } else {
        throw Invalid("missing output part");
    }
    out.flush();
    return out.total;
}

} // namespace didpix::fmt::kitti
