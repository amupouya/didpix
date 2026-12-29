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
    Profile p{{"kitti", "devkit", "text", "camera", mode == Mode::object ? "object" : "tracking"},
              "pixels, meters, radians",
              "zero-based pixels, bottom center, camera Y down"};
    for (auto &o : p.operations) {
        o = {Status::partial,
             "Camera yaw only. No raw-drive calibration inference.",
             "KITTI object and tracking devkits, tests/kitti.cpp",
             {"frame", "track", "truncated", "occluded", "alpha", "bbox", "dimensions", "location",
              "rotation_y", "score"},
             {"type", "bbox"}};
    }
    return p;
}
namespace {
void require(bool ok, Text key, size_t line) {
    if (!ok) {
        throw Invalid(std::string(key), line);
    }
}
bool angle(double n) {
    return n == -10 || std::abs(n) <= std::numbers::pi;
}
bool dim(double n) {
    return std::isfinite(n) && (n == -1 || n >= 0);
}
void spatial(const Row &r, size_t line) {
    auto d = r.dimensions;
    require(dim(d.width) && dim(d.height) && dim(d.length) && geo::finite(r.bottom) && angle(r.yaw),
            "spatial fields", line);
}
} // namespace
void Validate::row(const Row &r, size_t line) {
    bool track = file.mode == Mode::tracking;
    require(track == r.track.has_value() && (track || r.frame == file.id), "file frame", line);
    require(!r.label.empty() && r.label.find_first_of(" \t\r\n") == r.label.npos &&
                r.label.find('\0') == r.label.npos,
            "class", line);
    if (track) {
        require(*r.track >= 0 || (*r.track == -1 && r.ignored()), "track id", line);
        if (!r.ignored()) {
            require(keys.emplace(r.frame, *r.track).second, "duplicate track frame", line);
        }
    }
    auto t = r.truncated;
    require(t == -1 || (t >= 0 && (track ? (t <= 2 && std::trunc(t) == t) : t <= 1)), "truncation",
            line);
    require(r.occluded >= -1 && r.occluded <= 3 && angle(r.alpha), "visibility or alpha", line);
    require(geo::validate(r.pixels).issue == geo::BoxIssue::none, "image box", line);
    require(!r.score || std::isfinite(*r.score), "score", line);
    spatial(r, line);
}
std::optional<geo::Cuboid> cuboid(const Row &r) {
    spatial(r, 0);
    auto [h, w, length] = r.dimensions;
    auto b = r.bottom;
    if (r.ignored() || h <= 0 || w <= 0 || length <= 0 || r.yaw == -10 || b.x == -1000 ||
        b.y == -1000 || b.z == -1000) {
        return {};
    }
    b.y -= h / 2;
    if (!geo::finite(b)) {
        throw Invalid("center");
    }
    return geo::Cuboid{b, {length, h, w}, geo::axis_angle({0, 1, 0}, r.yaw)};
}
Row replace(Row r, const geo::Cuboid &box) {
    if (r.ignored()) {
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
    r.dimensions = {h, w, length};
    r.bottom = {box.center.x, box.center.y + h / 2, box.center.z};
    auto x = box.rotation.x_axis();
    r.yaw = std::atan2(-x.z, x.x);
    if (!cuboid(r)) {
        throw Invalid("sentinel collision");
    }
    return r;
}
std::vector<Bound> bind(const Labels &labels, const Calibration &c, ResourceKey expected,
                        unsigned camera, const Limits &l) {
    poll(l);
    limit(labels.rows.size() > l.rows);
    if (c.file != labels.file || c.revision != expected) {
        throw Invalid("calibration identity");
    }
    verify(c, camera);
    Validate validate{labels.file};
    std::vector<Bound> out;
    out.reserve(labels.rows.size());
    for (size_t i = 0; i < labels.rows.size(); ++i) {
        poll(l);
        auto &row = labels.rows[i];
        validate.row(row, i + 1);
        out.push_back({i, row.frame, cuboid(row)});
    }
    return out;
}
Export check(Labels data, std::optional<Calibration> c, ExportKey key,
             std::span<const Finding> findings, std::span<const Finding> decisions,
             const Limits &l) {
    poll(l);
    limit(data.rows.size() > l.rows);
    if (key.target != profile(data.file.mode).key) {
        throw Invalid("profile");
    }
    const io::Sink dry;
    Output out{l, dry, nullptr};
    labels(data, out);
    out.flush();
    if (c) {
        if (c->file != data.file ||
            c->revision != ResourceKey{key.resources.id, key.resources.revision}) {
            throw Invalid("calibration revision");
        }
        Output sidecar{l, dry, nullptr};
        matrices(*c, sidecar);
        sidecar.flush();
    }
    auto plan = fmt::check(std::move(key), findings, decisions, true, 32, {.stop = l.stop});
    return Export(std::move(data), std::move(c), std::move(plan), l);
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
