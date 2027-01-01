#include <didpix/apps/converter/detect.hpp>
#include <didpix/mask/measure.hpp>
#include <didpix/geo/polys.hpp>
#include <didpix/fmt/layout.hpp>
#include <charconv>
#include <stdexcept>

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

// Merge both cancellation sources once per operation, including bulk scans.
template <class Run>
auto with_options(const Options &settings, const Run &run) {
    auto options = settings;
    std::stop_source combined;
    auto cancel = [&] { combined.request_stop(); };
    std::stop_callback request_stop(settings.limits.stop, cancel),
        mask_stop(settings.mask.stop, cancel);
    options.limits.stop = combined.get_token();
    options.limits.check();
    if (options.bounds != Bounds::region && options.bounds != Bounds::authored) {
        throw std::invalid_argument("Unknown box policy");
    }
    return run(options);
}

} // namespace

struct detail::Preview {
    Request request;
    fmt::coco::Image image;
    const Options &options;
    size_t &used;
    Bindings bound;
    size_t next = 0;
    std::vector<Prepared> objects;
    std::vector<fmt::Finding> losses;

    // Resolve class choices from the index before decoding annotation geometry.
    void bind(const Source &source, const Mapping &mapping, size_t offset) {
        const auto &key = request.key;
        const auto &limits = options.limits;
        if (request.image.id != image.id || key.source != source.document() ||
            key.mapping != mapping.revision() || key.sidecars.size() != 1 ||
            key.target != fmt::yolo::profile(fmt::yolo::Task::detect).key ||
            fmt::relative_path(request.path) != request.path || !request.path.ends_with(".txt")) {
            throw std::invalid_argument("Invalid detection request");
        }
        auto selected = source.index().select(image.id);
        const auto count = selected.size();
        limits.check(offset + count);
        limits.emit(offset + count);
        if (!options.choices.empty() && options.choices.size() < offset + count) {
            throw std::invalid_argument("Missing class choice");
        }
        limits.charge(used, count,
                      sizeof(Label) + sizeof(Prepared) + sizeof(geo::XYXY) +
                          sizeof(fmt::yolo::Object) + sizeof(Link) + sizeof(fmt::Finding));
        std::vector<Label> labels;
        labels.reserve(count);
        for (auto position : selected) {
            limits.check();
            const auto &row = source.index().rows()[position];
            auto choice =
                options.choices.empty() ? std::nullopt : options.choices[offset + labels.size()];
            labels.push_back({{*row.id, key.source.revision}, {*row.category, choice}});
        }
        bound = mapping.bind(request.image.sample, key.source, labels, limits);
        objects.reserve(count);
    }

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
        if (options.bounds == Bounds::authored) {
            if (!std::holds_alternative<std::monostate>(a.segmentation)) {
                const auto field =
                    std::holds_alternative<fmt::coco::Rle>(a.segmentation) ? "mask" : "polygon";
                add({{who, field},
                     fmt::Change::omitted,
                     "Keep authored bbox and omit region",
                     *a.id,
                     fmt::Presence::absent});
            }
            return box;
        }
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

    void append(const fmt::coco::Item &item, const fmt::coco::Index &index) {
        const auto &a = std::get<fmt::coco::Annotation>(item.record);
        options.limits.check();
        ann::ObjectKey object{*a.id, request.key.source.revision};
        fmt::Subject who{request.image.sample, request.key.source, object, fmt::Entity::object};
        const auto first = losses.size();
        if (next < bound.findings.size() && bound.findings[next].field.subject == who) {
            add(std::move(bound.findings[next++]));
        }
        geo::XYXY box;
        try {
            box = substitute(a, who);
        } catch (const std::invalid_argument &e) {
            throw fmt::coco::Invalid(fmt::coco::Fault::shape,
                                     "segmentation (image " + std::to_string(a.image) +
                                         ", annotation " + std::to_string(*a.id) + ", " + e.what() +
                                         ")",
                                     index.revision(), index.rows()[item.row].range.offset(), a.id);
        }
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

    void read(const Source &source) {
        source.scan(
            image.id,
            [&](auto batch) {
                for (const auto &item : batch) {
                    append(item, source.index());
                }
            },
            256, options.limits.stop);
    }

    Detection finish(const Mapping &mapping);
};

Detection detail::Preview::finish(const Mapping &mapping) {
    const auto count = bound.rows.size();
    const auto &key = request.key;
    const auto &limits = options.limits;
    if (next != bound.findings.size() || objects.size() != count) {
        throw std::logic_error("Incomplete annotation evidence");
    }
    std::vector<geo::XYXY> boxes;
    std::vector<fmt::yolo::Object> rows;
    boxes.reserve(count);
    rows.reserve(count);
    for (size_t i = 0; i < count; ++i) {
        limits.check();
        auto &row = objects[i];
        auto &link = bound.rows[i];
        fmt::Subject who{request.image.sample, key.source, link.object, fmt::Entity::object};
        boxes.push_back(std::get<geo::XYXY>(row.geometry));
        rows.push_back({who,
                        link.target.value_or(link.source),
                        row.geometry,
                        {},
                        {},
                        row.score,
                        row.crowd,
                        key.sidecars.front(),
                        std::span(losses).subspan(row.first, row.count)});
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

Detection detect(const Source &source, const Mapping &mapping, Request request,
                 const Options &settings) {
    return with_options(settings, [&](const Options &options) {
        const auto id = request.image.id;
        size_t used = 0;
        detail::Preview preview{std::move(request), source.image(id), options, used};
        preview.bind(source, mapping, 0);
        if (!options.choices.empty() && options.choices.size() != preview.bound.rows.size()) {
            throw std::invalid_argument("Extra class choices");
        }
        preview.read(source);
        return preview.finish(mapping);
    });
}

namespace {
struct Selection {
    const Source &source;
    const Mapping &mapping;
    const RequestFor &request;
    const ReceiveDetection &receive;
    const Options &options;
    size_t used = 0, count = 0, findings = 0;

    void bind(detail::Preview &entry) {
        options.limits.check();
        entry.request = request(entry.image);
        entry.bind(source, mapping, count);
        count += entry.bound.rows.size();
    }

    void deliver(detail::Preview &entry) {
        options.limits.check();
        auto result = entry.finish(mapping);
        findings += result.findings().size();
        options.limits.emit(findings);
        receive(std::move(result));
        options.limits.check();
    }

    // Random access is free of file I/O on memory inputs. Complete one image
    // at a time without holding a second dataset-sized working set.
    void indexed() {
        for (const auto &ref : source.index().catalog().images) {
            detail::Preview entry{{}, source.image(ref.id), options, used};
            bind(entry);
            entry.read(source);
            deliver(entry);
        }
    }

    // Disk tables may be interleaved by image ID or in reverse table order.
    // Scatter only the prepared evidence. Region payloads expire with the batch.
    void physical() {
        using Slot = std::optional<detail::Preview>;
        const auto &limits = options.limits;
        limits.charge(used, source.size(), sizeof(Slot));
        std::vector<Slot> slots(source.size());
        const auto &index = source.index();
        auto slot = [&](fmt::coco::Id id) -> Slot & {
            return slots[&index.image(id) - index.catalog().images.data()];
        };
        source.scan_table(
            fmt::coco::Table::images,
            [&](auto batch) {
                for (const auto &item : batch) {
                    const auto &image = std::get<fmt::coco::Image>(item.record);
                    limits.charge(used, image.file.size(), 1);
                    limits.charge(used, image.extra.size(), sizeof(fmt::coco::Field));
                    for (const auto &field : image.extra) {
                        limits.charge(used, field.name.size() + field.json.size(), 1);
                    }
                    slot(image.id).emplace(Request{}, image, options, used);
                }
            },
            256, limits.stop);
        for (auto &entry : slots) {
            bind(entry.value());
        }
        source.scan_table(
            fmt::coco::Table::annotations,
            [&](auto batch) {
                for (const auto &item : batch) {
                    const auto &a = std::get<fmt::coco::Annotation>(item.record);
                    slot(a.image).value().append(item, index);
                }
            },
            256, limits.stop);
        for (auto &entry : slots) {
            deliver(entry.value());
            entry.reset();
        }
    }
};
} // namespace

void detect_all(const Source &source, const Mapping &mapping, const RequestFor &request,
                const ReceiveDetection &receive, const Options &settings) {
    if (!request || !receive) {
        throw std::invalid_argument("Missing image request builder or receiver");
    }
    with_options(settings, [&](const Options &options) {
        options.limits.check(source.size());
        options.limits.emit(source.size());
        Selection selection{source, mapping, request, receive, options};
        if (source.resident()) {
            selection.indexed();
        } else {
            selection.physical();
        }
        if (!options.choices.empty() && selection.count != options.choices.size()) {
            throw std::invalid_argument("Extra class choices");
        }
    });
}

} // namespace didpix::apps::converter
