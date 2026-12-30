#include <didpix/apps/augmentor/labels.hpp>

#include <algorithm>
#include <numeric>

namespace didpix::apps::augmentor {

namespace {
Footprint footprint(const ann::Geometry &g) {
    if (auto b = std::get_if<geo::XYXY>(&g)) {
        if (geo::validate(*b).issue != geo::BoxIssue::none) {
            return {};
        }
        auto m = geo::measure(*b);
        return {m.area, geo::Point2{m.cx, m.cy}};
    }
    if (auto b = std::get_if<geo::OBB>(&g)) {
        return {b->w * b->h, geo::Point2{b->cx, b->cy}};
    }
    if (auto p = std::get_if<geo::Polys>(&g)) {
        auto m = geo::measure(*p);
        return {m.area, m.centroid};
    }
    if (auto region = std::get_if<ann::Region>(&g)) {
        double area = 0, x = 0, y = 0;
        for (auto run : region->cells.spans()) {
            double count = run.x1 - run.x0;
            area += count;
            x += count * (double(run.x0) + run.x1) / 2;
            y += count * (run.y + .5);
        }
        if (area > 0) {
            return {area, geo::Point2{x / area, y / area}};
        }
    }
    return {};
}

// Retain disconnected line pieces as independent inputs for the next warp.
// The owner index is stable even when earlier objects disappear.
struct Pieces {
    std::vector<size_t> owners;
    std::vector<ann::Attachment> storage;
    std::vector<pipe::Label> inputs;

    void rebuild(std::span<const pipe::Label> original, std::vector<pipe::Derived> &rows,
                 size_t limit) {
        inputs.clear();
        storage.clear();
        owners.clear();
        auto add = [&](size_t i, ann::Geometry g) {
            if (owners.size() >= limit) {
                throw std::length_error("Fragment limit");
            }
            auto &shape = original[i].shape;
            storage.push_back({shape.id, shape.object, shape.version, shape.space, std::move(g)});
            owners.push_back(i);
        };
        for (size_t i = 0; i < rows.size(); ++i) {
            auto &row = rows[i];
            if (!row.geometry) {
                continue;
            }
            add(i, std::move(*row.geometry));
            row.geometry.reset();
            for (auto &piece : row.fragments) {
                add(i, std::move(piece));
            }
            row.fragments.clear();
        }
        inputs.reserve(storage.size());
        for (size_t i = 0; i < storage.size(); ++i) {
            auto &item = original[owners[i]];
            inputs.push_back({item.origin, storage[i], item.category, item.anchor});
        }
    }
};

void append(pipe::Derived &row, pipe::Derived part) {
    if (!row.geometry) {
        row = std::move(part);
        return;
    }
    if (!part.geometry) {
        return;
    }
    row.fragments.push_back(std::move(std::get<ann::Line>(*part.geometry)));
    for (auto &piece : part.fragments) {
        row.fragments.push_back(std::move(piece));
    }
}
} // namespace

Evidence labels(const Image &image, std::span<const pipe::Label> input,
                const ann::Skeleton *skeleton, pipe::LabelLimits limits, size_t max_events) {
    if (input.size() > limits.shapes) {
        throw std::length_error("Attachment limit");
    }
    auto ref = image.source.ref;
    Evidence out{image.source, image.recipe, image.seed, {}, {}, {}};
    out.original.reserve(input.size());
    out.rows.reserve(input.size());
    if (limits.stop.stop_requested()) {
        throw data::Cancelled();
    }
    for (auto &l : input) {
        if (l.origin != pipe::Origin{ref.key.id, ref.revision} ||
            l.shape.space.kind != ann::SpaceKind::edges) {
            throw std::invalid_argument("Wrong label source or coordinate space");
        }
        auto &s = l.shape;
        out.original.push_back(footprint(s.geometry));
        if (image.maps.empty()) {
            pipe::Witness witness{l.origin, s.object, s.id, s.version, l.category, l.anchor};
            out.rows.push_back({{witness}, s.geometry});
        }
    }
    Pieces pieces;
    pieces.owners.resize(input.size());
    std::iota(pieces.owners.begin(), pieces.owners.end(), 0);
    for (auto &map : image.maps) {
        auto active = input;
        if (!out.rows.empty()) {
            pieces.rebuild(input, out.rows, limits.shapes);
            active = pieces.inputs;
        }
        if (active.empty()) {
            break;
        }
        auto derived =
            pipe::labels(active, map.placement, map.horizontal ? skeleton : nullptr, limits);
        if (out.rows.empty()) {
            out.rows = std::move(derived);
        } else {
            for (size_t i = 0; i < derived.size(); ++i) {
                append(out.rows[pieces.owners[i]], std::move(derived[i]));
            }
        }
        std::optional<size_t> previous;
        for (auto index : pieces.owners) {
            if (index == previous) {
                continue;
            }
            previous = index;
            if (out.events.size() >= max_events) {
                throw std::length_error("Event limit");
            }
            auto &row = out.rows[index];
            Event event{map.stage,         index, !row.geometry, row.evidence.visibility,
                        row.evidence.size, {}};
            if (row.geometry) {
                if (auto b = std::get_if<geo::XYXY>(&*row.geometry)) {
                    event.box = *b;
                }
            }
            out.events.push_back(event);
        }
    }
    return out;
}

} // namespace didpix::apps::augmentor
