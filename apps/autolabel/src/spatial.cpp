#include <didpix/apps/autolabel/spatial.hpp>
#include <algorithm>
#include <array>
#include <stdexcept>

namespace didpix::apps::autolabel {
namespace {
scene::Source sensor(const Ticket &t, Task task) {
    validate(t);
    if (t.profile->spec().task != task || !t.pin.source.sensor) {
        throw std::invalid_argument("Missing sensor or incompatible task");
    }
    return *t.pin.source.sensor;
}
} // namespace

std::map<ann::ClassId, ElementGroup> group(const Ticket &t, const ann::Elements &domain,
                                           ann::Element kind, std::span<const predict::Label> rows,
                                           std::stop_token stop) {
    auto source = sensor(t, Task::elements);
    const auto &b = t.profile->spec().limits;
    if (rows.size() > b.candidates || rows.size() > b.workspace / sizeof(uint64_t) ||
        rows.size() > b.output / (sizeof(uint64_t) + sizeof(predict::Score))) {
        throw std::length_error("Element budget");
    }
    std::vector<uint64_t> ids;
    ids.reserve(rows.size());
    std::map<ann::ClassId, ElementGroup> out;
    for (const auto &[id, score] : rows) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Element grouping cancelled");
        }
        const auto mapped = t.profile->classes().resolve(score.channel, score.value);
        if (!mapped || mapped->label != score.label || !domain.contains({source, id}, kind)) {
            throw std::invalid_argument("Unknown element or score");
        }
        ids.push_back(id);
        auto &g = out[score.label];
        g.selection.kind = kind;
        g.selection.ids.push_back(id);
        g.scores.push_back(score);
    }
    if (!std::ranges::is_sorted(ids)) {
        std::ranges::sort(ids);
    }
    if (std::ranges::adjacent_find(ids) != ids.end()) {
        throw std::invalid_argument("Conflicting element labels");
    }
    return out;
}

Support depth(const Ticket &t, const scene::Depth &image, const mask::Runs &cells,
              std::stop_token stop) {
    auto shape = cells.shape();
    auto &dims = image.raw.layout().shape();
    if (sensor(t, Task::masks) != image.source || dims.size() != 2 || shape.depth != 1 ||
        shape.width != dims[1] || shape.height != dims[0]) {
        throw std::invalid_argument("Unaligned depth support");
    }
    std::array<scene::Reading, 1024> scratch;
    Support out;
    for (auto r : cells.spans()) {
        for (auto x = r.x0; x < r.x1;) {
            auto n = std::min<uint32_t>(r.x1 - x, scratch.size());
            auto block = std::span(scratch).first(n);
            scene::read_depth(image, {{x, r.y, 0}, {x + n, r.y + 1, 1}}, block, stop);
            for (auto &reading : block) {
                if (reading.valid && reading.meters) {
                    ++out.valid;
                } else {
                    ++out.unknown;
                }
            }
            x += n;
        }
    }
    return out;
}

VolumeSupport volume(const Ticket &t, const scene::Volume &v, const mask::Runs &cells,
                     std::stop_token stop) {
    auto size = v.grid().shape();
    if (sensor(t, Task::voxels) != v.source() ||
        cells.shape() != mask::Shape{size.x, size.y, size.z}) {
        throw std::invalid_argument("Unaligned voxel grid");
    }
    VolumeSupport out{v.frame(), v.grid(), {}};
    // Intersect ordered scanline intervals without expanding the voxel grid.
    std::span<const mask::Run> known;
    if (v.occupancy()) {
        known = v.occupancy()->known.spans();
    }
    size_t i = 0;
    for (auto r : cells.spans()) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Volume inspection cancelled");
        }
        auto key = std::pair{r.z, r.y};
        while (i < known.size() &&
               std::tuple{known[i].z, known[i].y, known[i].x1} <= std::tuple{r.z, r.y, r.x0}) {
            ++i;
        }
        uint64_t valid = 0;
        for (auto k = i; k < known.size(); ++k) {
            auto q = known[k];
            if (std::pair{q.z, q.y} != key || q.x0 >= r.x1) {
                break;
            }
            valid += std::min(q.x1, r.x1) - std::max(q.x0, r.x0);
        }
        out.support.valid += valid;
        out.support.unknown += r.x1 - r.x0 - valid;
    }
    return out;
}

std::vector<ann::Display> linked(const Ticket &t, std::span<const ann::Observation> views,
                                 std::span<const std::optional<scene::Id>> calibration) {
    validate(t);
    if (!t.pin.source.sensor || views.size() != calibration.size() ||
        views.size() > t.profile->spec().limits.candidates) {
        throw std::invalid_argument("Missing linked view context");
    }
    std::vector<ann::Display> result;
    result.reserve(views.size());
    for (size_t i = 0; i < views.size(); ++i) {
        auto &key = views[i].key;
        if (key.scene != t.pin.source.sensor->scene ||
            (t.pin.context.target && key.object != *t.pin.context.target)) {
            throw std::invalid_argument("Foreign view");
        }
        result.push_back(ann::resolve(views[i], calibration[i]));
    }
    return result;
}
} // namespace didpix::apps::autolabel
