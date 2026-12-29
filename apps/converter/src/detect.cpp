#include <didpix/apps/converter/detect.hpp>
#include <didpix/mask/measure.hpp>
#include <didpix/geo/polys.hpp>
#include <didpix/fmt/layout.hpp>
#include <charconv>
#include <algorithm>

namespace didpix::apps::converter {
namespace {

// Keep the exact replacement in the approval, even when two masks have
// the same area. Source revision and object key identify the original mask.
std::string coordinates(geo::XYXY box) {
    std::string result;
    for (double value : {box.x1, box.y1, box.x2, box.y2}) {
        char digits[64];
        auto end = std::to_chars(digits, digits + sizeof(digits), value).ptr;
        if (!result.empty()) {
            result.push_back(' ');
        }
        result.append(digits, end);
    }
    return result;
}

struct Prepared {
    ann::Geometry geometry;
    std::optional<double> score;
    std::optional<bool> crowd;
    size_t first, count;
};

struct Preview {
    const Request &request;
    const Options &options;
    size_t used = 0;
    std::vector<Label> labels;
    std::vector<Prepared> objects;
    std::vector<fmt::Finding> losses;

    void add(fmt::Finding loss) {
        const auto &limits = options.limits;
        limits.emit(losses.size() + 1);
        limits.charge(used, 1, sizeof(loss));
        limits.charge(used, loss.field.path.size() + loss.reason.size(), 1);
        for (auto *value : {&loss.before, &loss.after}) {
            if (auto text = std::get_if<std::string>(value)) {
                limits.charge(used, text->size(), 1);
            }
        }
        losses.push_back(std::move(loss));
    }

    geo::XYXY substitute(const fmt::coco::Annotation &a, const fmt::Subject &who) {
        auto box = geo::convert<geo::XYXY>(*a.box);
        std::optional<geo::XYXY> enclosure;
        const auto *mask = std::get_if<fmt::coco::Rle>(&a.segmentation);
        if (mask) {
            auto budget = options.mask;
            budget.stop = options.limits.stop;
            auto runs = fmt::coco::unpack(*mask, budget);
            if (auto w = mask::measure(runs, budget.stop).bounds) {
                enclosure = geo::XYXY{double(w->begin.x), double(w->begin.y), double(w->end.x),
                                      double(w->end.y)};
            }
        } else if (auto parts = std::get_if<fmt::coco::Parts>(&a.segmentation)) {
            // COCO shells are independent and may overlap.
            geo::Polygon polygon;
            for (const auto &part : *parts) {
                options.limits.check();
                polygon.shell.assign(part.begin(), part.end());
                auto bounds = geo::measure(std::span(&polygon, 1)).bounds.value();
                enclosure = enclosure ? geo::enclosing(*enclosure, bounds) : bounds;
            }
        } else {
            return box;
        }

        const auto field = mask ? "mask" : "polygon";
        if (!enclosure) {
            add({{who, field}, fmt::Change::invalid, "Empty region has no detection box"});
            return box;
        }
        auto after = coordinates(*enclosure);
        add({{who, field},
             fmt::Change::approximated,
             "Replace region with its tight bounds",
             *a.id,
             after,
             "px"});
        if (*enclosure != box) {
            add({{who, "bbox"},
                 fmt::Change::approximated,
                 "Replace authored bounds",
                 coordinates(box),
                 after,
                 "px"});
        }
        return *enclosure;
    }

    void append(const fmt::coco::Annotation &a) {
        const auto i = labels.size();
        auto choice = options.choices.empty() ? std::nullopt : options.choices[i];
        ann::ObjectKey object{*a.id, request.key.source.revision};
        labels.push_back({object, {a.category, choice}});
        fmt::Subject who{request.image.sample, request.key.source, object, fmt::Entity::object};
        const auto first = losses.size();
        auto box = substitute(a, who);
        if (a.area) {
            add({{who, "area"},
                 fmt::Change::omitted,
                 "No area column",
                 *a.area,
                 fmt::Presence::absent,
                 "px²"});
        }
        for (auto &field : a.extra) {
            add({{who, "extra." + field.name},
                 fmt::Change::omitted,
                 "No extension column",
                 field.json,
                 fmt::Presence::absent});
        }
        objects.push_back({box, a.score, a.crowd, first, losses.size() - first});
    }
};

} // namespace

Detection detect(const Source &source, const Mapping &mapping, Request request,
                 const Options &options) {
    const auto &limits = options.limits;
    limits.check();
    const auto &key = request.key;
    if (key.source != source.document() || key.mapping != mapping.revision() ||
        key.sidecars.size() != 1 || key.target != fmt::yolo::profile(fmt::yolo::Task::detect).key ||
        fmt::relative_path(request.path) != request.path || !request.path.ends_with(".txt")) {
        throw std::invalid_argument("Invalid detection request");
    }
    auto id = request.image.id;
    auto image = source.image(id);
    auto count = source.rows(id).size();
    limits.check(count);
    limits.emit(count);
    if (!options.choices.empty() && options.choices.size() != count) {
        throw std::invalid_argument("Expected one split choice per annotation");
    }

    Preview preview{request, options};
    limits.charge(preview.used, count,
                  sizeof(Label) + sizeof(Prepared) + sizeof(geo::XYXY) + sizeof(fmt::yolo::Object) +
                      sizeof(Link) + sizeof(fmt::Finding));
    preview.labels.reserve(count);
    preview.objects.reserve(count);
    source.scan(
        id,
        [&](auto batch) {
            for (const auto &item : batch) {
                preview.append(std::get<fmt::coco::Annotation>(item.record));
            }
        },
        256, limits.stop);

    auto bound = mapping.bind(request.image.sample, key.source, preview.labels, limits);
    std::vector<geo::XYXY> boxes;
    std::vector<fmt::yolo::Object> rows;
    boxes.reserve(count);
    rows.reserve(count);
    // Append mapping evidence to the corresponding object's loss span.
    // Allocate the final pool once so the borrowed spans cannot move.
    std::vector<fmt::Finding> pool;
    pool.reserve(preview.losses.size() + bound.findings.size());
    auto next = bound.findings.begin();
    for (size_t i = 0; i < count; ++i) {
        limits.check();
        auto &row = preview.objects[i];
        auto &link = bound.rows[i];
        fmt::Subject who{request.image.sample, key.source, link.object, fmt::Entity::object};
        auto start = pool.size();
        for (size_t j = 0; j < row.count; ++j) {
            pool.push_back(std::move(preview.losses[row.first + j]));
        }
        if (next != bound.findings.end() && next->field.subject == who) {
            pool.push_back(std::move(*next++));
        }
        boxes.push_back(std::get<geo::XYXY>(row.geometry));
        rows.push_back({who,
                        link.target.value_or(link.source),
                        row.geometry,
                        {},
                        {},
                        row.score,
                        row.crowd,
                        key.sidecars.front(),
                        std::span(pool).subspan(start)});
    }
    auto extent = geo::Size2{double(image.shape.width), double(image.shape.height)};
    auto output =
        fmt::yolo::prepare(key, {}, rows, mapping.classes(), extent,
                           {.rows = limits.rows, .bytes = limits.bytes, .stop = limits.stop});
    limits.emit(output.findings().size());
    Sidecar sidecar{std::move(request),   std::move(image.file), image.shape.width,
                    image.shape.height,   image.license,         std::move(image.extra),
                    std::move(bound.rows)};
    return Detection(std::move(sidecar), std::move(boxes), std::move(output));
}
} // namespace didpix::apps::converter
