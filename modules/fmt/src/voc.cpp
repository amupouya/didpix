#include "voc.hpp"
#include <algorithm>
#include <cmath>

namespace didpix::fmt::voc {

namespace {

using namespace detail;
constexpr int64_t bound = 9007199254740991LL;

void convention(Convention c) {
    if (c < Convention::one_inclusive || c > Convention::zero_half_open) {
        throw std::invalid_argument("Unknown VOC coordinate convention");
    }
}

void valid(geo::XYXY box) {
    if (geo::validate(box).issue != geo::BoxIssue::none) {
        throw Invalid("bndbox");
    }
}

} // namespace

Invalid::Invalid(std::string path, uint64_t row, uint64_t pos)
    : std::invalid_argument("Invalid VOC " + path + " at line " + std::to_string(row)),
      field(std::move(path)), line(row), offset(pos) {}

Profile profile(Dialect d) {
    convention(d.coordinates);
    if ((d.year != Year::voc2007 && d.year != Year::voc2012) || d.task < Task::detection ||
        d.task > Task::segmentation || (d.task == Task::segmentation && d.year != Year::voc2012)) {
        throw std::invalid_argument("Unsupported VOC profile");
    }
    constexpr std::array tasks = {"detection", "classification", "segmentation"};
    constexpr std::array dialects = {"one-inclusive", "zero-inclusive", "zero-half-open"};
    Profile result{{"pascal.voc", d.year == Year::voc2007 ? "2007" : "2012",
                    dialects[size_t(d.coordinates)], "image", tasks[size_t(d.task)]},
                   d.task == Task::classification ? "membership" : "pixels",
                   dialects[size_t(d.coordinates)]};
    for (auto &op : result.operations) {
        op = {Status::partial,
              "Explicit integer convention. The caller supplies image and palette evidence.",
              "VOC native fixtures in tests/voc.cpp",
              {"image", "split"},
              {"image"}};
        if (d.task == Task::detection) {
            op.fields = {"name", "pose", "bndbox", "difficult", "truncated", "occluded"};
        } else if (d.task == Task::segmentation) {
            op.fields = {"class_index", "object_index", "void"};
        } else {
            op.fields = {"stem", "membership"};
        }
    }
    return result;
}

geo::XYXY pixels(Box b, Convention c) {
    convention(c);
    for (auto v : b) {
        if (v > bound || v < -bound) {
            throw Invalid("integer precision");
        }
    }
    auto lo = c == Convention::one_inclusive ? 1 : 0;
    auto hi = c == Convention::zero_inclusive ? 1 : 0;
    geo::XYXY box{double(b[0] - lo), double(b[1] - lo), double(b[2] + hi), double(b[3] + hi)};
    valid(box);
    return box;
}

// Measure rounding loss in the source pixel space after translating the chosen endpoint
// convention.
Quantized project(geo::XYXY box, Convention c, Rounding rounding) {
    convention(c);
    valid(box);
    if (rounding < Rounding::exact || rounding > Rounding::nearest) {
        throw std::invalid_argument("Unknown VOC rounding");
    }
    std::array edges = {box.x1, box.y1, box.x2, box.y2};
    Quantized q{};
    for (size_t i = 0; i < 4; ++i) {
        double x = edges[i], v = x;
        if (rounding == Rounding::outward) {
            v = i < 2 ? std::floor(x) : std::ceil(x);
        } else if (rounding == Rounding::nearest) {
            v = std::round(x);
        } else if (std::trunc(x) != x) {
            throw Invalid("fractional bndbox");
        }
        if (std::abs(v) > double(bound) + 1) {
            throw Invalid("integer precision");
        }
        q.wire[i] = int64_t(v) + (i < 2 && c == Convention::one_inclusive) -
                    (i >= 2 && c == Convention::zero_inclusive);
        q.delta[i] = v - x;
    }
    (void)pixels(q.wire, c);
    return q;
}

void verify(const Document &document, const Image &img) {
    frame(document.shape);
    if (relative_path(document.file) != relative_path(img.file)) {
        throw Invalid("filename");
    }
    if (document.shape != img.shape ||
        (document.channels && img.channels && document.channels != img.channels) ||
        document.channels == 0 || img.channels == 0) {
        throw Invalid("size");
    }
}

Binding attach(const Object &row, const Ids &classes, const Scope &scope, ann::ObjectKey object,
               ann::SampleId sample, ann::SchemaVersion schema, ann::ShapeId shape,
               uint64_t revision, ann::Space space) {
    if (scope.kind != Entity::category || space.kind != ann::SpaceKind::edges) {
        throw std::invalid_argument("Invalid VOC binding context");
    }
    auto match = classes.find(scope, row.name);
    if (!match) {
        throw Invalid("object.name");
    }
    valid(row.box);
    return {
        {object, sample, schema, {{match->local}}, ann::Subject::instance, ann::Origin::imported},
        {shape, object, revision, space, row.box}};
}

Export prepare(const Document &doc, const Image &img, Dialect d, ExportKey key,
               std::span<const Subject> subjects, Rounding rounding,
               std::span<const Finding> losses, const Limits &limits) {
    poll(limits);
    verify(doc, img);
    if (d.task != Task::detection || profile(d).key != key.target ||
        (!subjects.empty() && subjects.size() != doc.objects.size()) || !limits.chunk) {
        throw std::invalid_argument("Inconsistent VOC export context");
    }
    limit(doc.objects.size() > limits.rows || losses.size() > limits.rows);
    Export e(std::move(key), limits);
    e.findings_.assign(losses.begin(), losses.end());
    std::vector<Box> boxes;
    boxes.reserve(doc.objects.size());
    constexpr std::array paths = {"bbox.x1", "bbox.y1", "bbox.x2", "bbox.y2"};
    for (size_t i = 0; i < doc.objects.size(); ++i) {
        poll(limits);
        auto b = doc.objects[i].box;
        auto q = project(b, d.coordinates, rounding);
        boxes.push_back(q.wire);
        std::array before = {b.x1, b.y1, b.x2, b.y2};
        for (size_t j = 0; j < 4; ++j) {
            if (q.delta[j] == 0) {
                continue;
            }
            if (subjects.empty()) {
                throw std::invalid_argument("Quantization requires an object identity");
            }
            e.findings_.push_back({{subjects[i], paths[j]},
                                   Change::quantized,
                                   "Integer VOC coordinate",
                                   before[j],
                                   before[j] + q.delta[j],
                                   "px"});
        }
    }
    e.xml_ = detail::xml(doc, boxes, limits);
    return e;
}

Plan Export::check(std::span<const Finding> decisions) const {
    return fmt::check(key_, findings_, decisions, true, 32, {.stop = limits_.stop});
}

uint64_t Export::write(const ExportKey &current, const io::Sink &sink,
                       std::span<const Finding> decisions, uint64_t *accepted) const {
    if (accepted) {
        *accepted = 0;
    }
    if (!sink) {
        throw std::invalid_argument("Missing VOC sink");
    }
    check(decisions).require(current);
    auto bytes = std::as_bytes(std::span(xml_));
    size_t sent = 0;
    while (!bytes.empty()) {
        poll(limits_);
        auto chunk = bytes.first(std::min(limits_.chunk, bytes.size()));
        sink(chunk);
        sent += chunk.size();
        if (accepted) {
            *accepted = sent;
        }
        bytes = bytes.subspan(chunk.size());
    }
    poll(limits_);
    return sent;
}

} // namespace didpix::fmt::voc
