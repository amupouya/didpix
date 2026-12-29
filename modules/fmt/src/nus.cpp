#include "nus.hpp"
#include <algorithm>
#include <set>

namespace didpix::fmt::nus {

using namespace detail;

Invalid::Invalid(Kind table, std::string id, std::string key)
    : std::invalid_argument("Invalid nuScenes " + key + " for " + id), table(table),
      token(std::move(id)), field(std::move(key)) {}

std::string_view name(Kind kind) {
    static constexpr Text names[] = {
        "scene",    "sample",   "sample_data",       "sensor",    "calibrated_sensor", "ego_pose",
        "instance", "category", "sample_annotation", "attribute", "visibility",        "log",
        "map",      "lidarseg", "panoptic"};
    if (kind < Kind::scene || kind > Kind::panoptic) {
        throw Invalid(kind, {}, "table");
    }
    return names[size_t(kind)];
}

Profile profile(Extensions e) {
    std::string task = "annotations";
    if (e.lidarseg) {
        task += "+lidarseg";
    }
    if (e.panoptic) {
        task += "+panoptic";
    }
    Profile result{{"nuscenes", "v1.0", "json", "multisensor", task},
                   "meters, microseconds",
                   "global centers, width length height, scalar-first quaternions"};
    for (auto &operation : result.operations) {
        operation = {
            Status::partial,
            "Closed table selections. External files and decoded point labels are caller supplied.",
            "nuScenes v1.0 schema, tests/nus.cpp",
            {"token", "timestamp", "translation", "rotation", "keyframe", "prev", "next"},
            {}};
    }
    return result;
}

Index::Index(data::Version version, std::span<const Table> sources, Extensions ext,
             const Limits &limits)
    : revision(version), extensions(ext) {
    poll(limits);
    uint64_t bytes = 0;
    for (auto &t : sources) {
        (void)name(t.kind);
        if (!tables.emplace(t.kind, t.revision).second) {
            throw Invalid(t.kind, {}, "duplicate table");
        }
        limit(t.source.remaining() > limits.bytes - bytes);
        bytes += t.source.remaining();
        auto remaining = limits;
        remaining.rows -= rows.size();
        auto batch = read(t, remaining);
        rows.insert(rows.end(), std::make_move_iterator(batch.begin()),
                    std::make_move_iterator(batch.end()));
    }
    if (tables.contains(Kind::lidarseg) != ext.lidarseg ||
        tables.contains(Kind::panoptic) != ext.panoptic) {
        throw Invalid(Kind::sample_data, {}, "extension declaration");
    }
    // All backing strings are now stable. No view is taken during vector growth.
    for (size_t i = 0; i < rows.size(); ++i) {
        poll(limits);
        auto &row = rows[i];
        require(keys.emplace(std::pair<Kind, Text>{row.kind, row.token}, i).second, row,
                "duplicate token");
        if (auto c = std::get_if<Category>(&row.payload); c && c->index) {
            require(categories.emplace(*c->index, i).second, row, "duplicate category index");
        }
    }
    validate(limits);
}

Dataset::Dataset(data::Version v, std::span<const Table> tables, Extensions e, const Limits &limits)
    : index_(std::make_shared<const Index>(v, tables, e, limits)) {}

data::Version Dataset::revision() const {
    return index_->revision;
}

Extensions Dataset::extensions() const {
    return index_->extensions;
}

std::span<const Row> Dataset::rows() const & noexcept {
    return index_->rows;
}

std::optional<ResourceKey> Dataset::resource(Kind k) const {
    auto it = index_->tables.find(k);
    if (it == index_->tables.end()) {
        return {};
    }
    return it->second;
}

std::optional<size_t> Dataset::find(Kind k, Text token) const {
    auto it = index_->keys.find({k, token});
    if (it == index_->keys.end()) {
        return {};
    }
    return it->second;
}

Observation Dataset::observe(size_t id, Frames frames) const {
    auto &ix = *index_;
    auto &row = ix.rows.at(id);
    require(row.kind == Kind::sample_data, row, "observation");
    auto &d = std::get<Data>(row.payload);
    auto s = ix.resolve(Kind::sample, d.sample),
         c = ix.resolve(Kind::calibrated_sensor, d.calibration),
         e = ix.resolve(Kind::ego_pose, d.ego);
    auto &cal = std::get<Calibration>(ix.rows[c].payload);
    auto &ego = std::get<Ego>(ix.rows[e].payload);
    auto sensor = ix.resolve(Kind::sensor, cal.sensor);
    for (auto f : {frames.sensor, frames.ego, frames.world}) {
        require(f.meters_per_unit == 1 && f.hand == geo::Hand::right, row,
                "frame units or handedness");
    }
    auto local = geo::Pose(frames.sensor, frames.ego, cal.local.rotation, cal.local.translation);
    auto global = geo::Pose(frames.ego, frames.world, ego.world.rotation, ego.world.translation);
    return {id,         s,
            c,          sensor,
            e,          std::get<Sample>(ix.rows[s].payload).tick,
            d.tick,     ego.tick,
            d.keyframe, geo::then(local, global)};
}

std::vector<Point> Dataset::points(size_t file, std::span<const uint32_t> codes,
                                   std::span<const uint64_t> ids, const Limits &limits) const {
    poll(limits);
    limit(codes.size() > limits.points);
    auto &row = index_->rows.at(file);
    bool pan = row.kind == Kind::panoptic;
    require((pan || row.kind == Kind::lidarseg) && ids.size() == codes.size(), row,
            "point association");
    std::vector<Point> out;
    out.reserve(ids.size());
    std::vector<uint64_t> check;
    if (!std::ranges::is_sorted(ids)) {
        check.assign(ids.begin(), ids.end());
        std::ranges::sort(check);
    }
    auto ordered = check.empty() ? ids : std::span<const uint64_t>(check);
    require(std::ranges::adjacent_find(ordered) == ordered.end(), row, "duplicate point id");
    for (size_t i = 0; i < codes.size(); ++i) {
        if (!(i % 2048)) {
            poll(limits);
        }
        auto code = codes[i];
        require(code <= (pan ? 65535u : 255u), row, "point code");
        auto it = index_->categories.find(pan ? code / 1000 : code);
        require(it != index_->categories.end(), row, "point category");
        out.push_back(
            {ids[i], it->second, pan ? std::optional<uint32_t>{code % 1000} : std::nullopt});
    }
    return out;
}

Closure Dataset::close(std::span<const size_t> selection, const Limits &limits) const {
    poll(limits);
    limit(selection.size() > limits.rows);
    auto &ix = *index_;
    std::vector<bool> included(ix.rows.size());
    Closure out;
    auto add = [&](size_t i) {
        if (included.at(i)) {
            return;
        }
        limit(out.rows.size() >= limits.rows);
        included[i] = true;
        out.rows.push_back(i);
    };
    for (auto i : selection) {
        add(i);
    }
    auto given = out.rows.size();
    bool vocabulary = false;
    size_t visited = 0;
    for (size_t pos = 0; pos < out.rows.size(); ++pos) {
        poll(limits);
        size_t i = out.rows[pos];
        for (auto j = ix.offsets[i]; j < ix.offsets[i + 1]; ++j) {
            limit(visited++ >= limits.links);
            add(ix.links[j]);
        }
        if (!vocabulary && std::holds_alternative<PointFile>(ix.rows[i].payload)) {
            vocabulary = true;
            for (auto &entry : ix.categories) {
                add(entry.second);
            }
        }
    }
    out.added.assign(out.rows.begin() + given, out.rows.end());
    std::ranges::sort(out.rows);
    return out;
}

} // namespace didpix::fmt::nus
