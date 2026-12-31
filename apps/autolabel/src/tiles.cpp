#include <didpix/apps/autolabel/tiles.hpp>
#include <didpix/ann/edit.hpp>
#include <algorithm>
#include <stdexcept>

namespace didpix::apps::autolabel {
Tiles::Tiles(Ticket ticket, int w, int h, predict::Grid grid)
    : ticket_(std::move(ticket)), windows_(w, h, grid) {
    validate(ticket_);
    if (ticket_.profile->spec().task != Task::detect) {
        throw std::invalid_argument("Detection tiles required");
    }
    data::Limits limits{.bytes = ticket_.profile->spec().limits.workspace};
    size_t bytes = 0;
    limits.charge(bytes, windows_.size(), sizeof(decltype(tiles_)::value_type));
    tiles_.resize(windows_.size());
}

void Tiles::add(size_t id, std::vector<predict::Region> rows) {
    if (!id || id > tiles_.size() || tiles_[id - 1]) {
        throw std::invalid_argument("Duplicate or unknown window");
    }
    const auto &limit = ticket_.profile->spec().limits;
    if (rows.size() > std::min(limit.candidates, limit.output / sizeof(predict::Region)) - count_) {
        throw std::length_error("Tile candidate budget");
    }
    // A moved vector can retain more capacity than its logical row count.
    // Charge all owned rings before publishing even the last tile of the pass.
    data::Limits storage{.bytes = limit.output};
    auto bytes = retained_;
    storage.charge(bytes, rows.capacity(), sizeof(predict::Region));
    auto a = ticket_.pin.source.asset;
    const auto w = windows_[id - 1];
    for (auto &r : rows) {
        storage.charge(bytes, r.outline.capacity(), sizeof(geo::Polygon));
        for (auto &polygon : r.outline) {
            storage.charge(bytes, polygon.shell.capacity(), sizeof(geo::Point2));
            storage.charge(bytes, polygon.holes.capacity(), sizeof(geo::Ring));
            for (auto &hole : polygon.holes) {
                storage.charge(bytes, hole.capacity(), sizeof(geo::Point2));
            }
        }
        auto b = r.bounds;
        if (r.origin != pipe::Origin{a.id, a.revision} || r.tile != id ||
            !(b.x2 > w.x && b.y2 > w.y && b.x1 < w.x + w.width && b.y1 < w.y + w.height)) {
            throw std::invalid_argument("Foreign window or padding-only result");
        }
    }
    retained_ = bytes;
    count_ += rows.size();
    tiles_[id - 1] = std::move(rows);
}

namespace {
/// Index only leading edges. Dense coincident edges have an explicit work limit.
void contacts(Mosaic &m, bool horizontal, size_t &left, std::stop_token stop) {
    using Edge = std::pair<double, ann::ClassId>;
    using Entry = std::pair<Edge, size_t>;
    std::vector<Entry> starts;
    starts.reserve(m.selected.selection.kept.size());
    for (auto i : m.selected.selection.kept) {
        auto &r = m.rows[i];
        starts.emplace_back(std::pair{horizontal ? r.bounds.y1 : r.bounds.x1, r.score.label}, i);
    }
    std::ranges::sort(starts);
    for (auto i : m.selected.selection.kept) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Seam scan cancelled");
        }
        auto &a = m.rows[i];
        auto b = a.bounds;
        auto [p, end] = std::ranges::equal_range(
            starts, Edge{horizontal ? b.y2 : b.x2, a.score.label}, {}, &Entry::first);
        for (; p != end; ++p) {
            if (!left) {
                throw std::length_error("Seam comparison limit");
            }
            --left;
            auto &other = m.rows[p->second];
            auto c = other.bounds;
            if (a.tile != other.tile &&
                (horizontal ? b.x1 < c.x2 && b.x2 > c.x1 : b.y1 < c.y2 && b.y2 > c.y1)) {
                m.unresolved.emplace_back(i, p->second);
            }
        }
    }
}
} // namespace

Mosaic Tiles::finish(const Live &live, predict::Cutoffs policy, size_t comparisons,
                     std::stop_token stop) && {
    if (!fresh(ticket_, live) || stop.stop_requested()) {
        throw std::runtime_error("Obsolete mosaic");
    }
    for (auto &tile : tiles_) {
        if (!tile) {
            throw std::domain_error("Missing tile");
        }
    }
    Mosaic m{ticket_, {}, {}, {}};
    m.rows.reserve(count_);
    for (auto &tile : tiles_) {
        for (auto &r : *tile) {
            m.rows.push_back(std::move(r));
        }
        tile.reset();
    }
    m.selected = predict::retune(ticket_.profile->classes(), m.rows, policy, stop);
    contacts(m, false, comparisons, stop);
    contacts(m, true, comparisons, stop);
    return m;
}

Mosaic tiled(const Detector &adapter, const Ticket &t, img::View image, predict::Grid grid,
             const Live &live, predict::Cutoffs policy, std::stop_token stop) {
    if (t.profile != adapter.profile() || !fresh(t, live)) {
        throw std::invalid_argument("Inactive tile request");
    }
    const auto &s = t.profile->spec();
    if (s.retention == Retention::raw) {
        throw std::invalid_argument("Capture raw tiles through the window reader");
    }
    if (image.bytes().size() > s.limits.input) {
        throw std::length_error("Image input budget");
    }
    Tiles tiles(t, image.cols(), image.rows(), grid);
    auto budget = adapter.budget();
    if (auto fixed = s.limits.fixed_batch) {
        if (tiles.windows().size() % fixed) {
            throw std::length_error("Incomplete fixed tile batch");
        }
        budget.items = fixed;
    }
    auto collect = [&](size_t, auto, predict::Execution &&out) {
        if (!fresh(t, live)) {
            throw std::runtime_error("Obsolete tile request");
        }
        for (auto &p : out.images) {
            tiles.add(p.tile, std::move(p.regions));
        }
    };
    auto a = t.pin.source.asset;
    predict::dispatch_tiles(adapter.worker(), {a.id, a.revision}, image, grid, collect, budget,
                            stop);
    return std::move(tiles).finish(live, policy, 1u << 20, stop);
}

ann::Region stitch(const Evidence &a, const Evidence &b, uint64_t correspondence, size_t limit,
                   std::stop_token stop) {
    if (!correspondence || a.origin().tiles.empty() || b.origin().tiles.empty() ||
        a.origin().tiles == b.origin().tiles || a.ticket() != b.ticket() || !a.payload() ||
        !b.payload() || a.candidate().id == b.candidate().id) {
        throw std::invalid_argument("Missing mask correspondence");
    }
    auto &x = a.payload()->record();
    auto &y = b.payload()->record();
    if (x.shapes.size() != 1 || y.shapes.size() != 1 || x.object.labels.size() != 1 ||
        y.object.labels.size() != 1 || x.object.labels[0].id != y.object.labels[0].id ||
        x.shapes[0].get().space != y.shapes[0].get().space) {
        throw std::invalid_argument("Incompatible mask sources");
    }
    auto u = std::get_if<ann::Region>(&x.shapes[0].get().geometry);
    auto v = std::get_if<ann::Region>(&y.shapes[0].get().geometry);
    if (!u || !v || u->segment != v->segment || u->kind != v->kind) {
        throw std::invalid_argument("Incompatible regions");
    }
    return {ann::merge(*u, *v, limit, stop), u->kind, u->segment};
}
} // namespace didpix::apps::autolabel
