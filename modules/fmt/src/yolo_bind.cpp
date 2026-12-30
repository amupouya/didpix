#include "yolo.hpp"
#include <algorithm>
#include <cmath>

namespace didpix::fmt::yolo {

namespace {

using T = yolo_txt::Task;
using namespace detail;

void frame(geo::Size2 extent) {
    if (!(extent.width > 0 && extent.height > 0 && std::isfinite(extent.width) &&
          std::isfinite(extent.height))) {
        throw std::invalid_argument("Invalid image extent");
    }
}

// For an interval ending at the frame edge the exact normalized length
// is 2*(1-center). Independent rounding of length and center can violate
// that equality. Round the length inward only for an exact edge contact.
// Leave out-of-frame source coordinates to the strict label validator.
void preserve_edges(geo::XYXY pixels, geo::Size2 extent, geo::CXCYWH &box) {
    if (pixels.x1 >= 0 && pixels.x2 == extent.width) {
        box.w = std::min(box.w, 2 * (1 - box.cx));
    }
    if (pixels.y1 >= 0 && pixels.y2 == extent.height) {
        box.h = std::min(box.h, 2 * (1 - box.cy));
    }
}

bool simple(std::span<const geo::Point2> points, geo::Polygon &scratch) {
    scratch.shell.assign(points.begin(), points.end());
    return geo::validate(geo::PolyView(&scratch, 1)).issue == geo::PolyIssue::none;
}

} // namespace

Projection bind(const yolo_txt::Batch &input, const Classes &classes, geo::Size2 extent,
                const yolo_txt::Limits &limits) {
    frame(extent);
    auto options = limits;
    // Reuse the codec'extent diagnostics. A decoded batch has strictly increasing
    // positions, so no second numeric validator or per-record lookup is needed.
    options.examples = input.rows.size();
    auto report = yolo_txt::inspect(input, options);
    size_t invalid = 0;
    Projection projection;
    if (!input.boxes.empty()) {
        projection.boxes = yolo_txt::pixels(input, extent, limits);
    }
    projection.rows.reserve(input.rows.size());
    projection.points.reserve(input.points.size());
    geo::Polygon scratch;
    for (size_t i = 0; i < input.rows.size(); ++i) {
        poll(limits.stop);
        auto &row = input.rows[i];
        auto &result = projection.rows.emplace_back(Bound{classes.decode(row.category)});
        for (size_t j = row.first; j < row.first + row.count; ++j) {
            if (!(j % 2048)) {
                poll(limits.stop);
            }
            auto v = input.points[j];
            projection.points.push_back({v.x * extent.width, v.y * extent.height});
        }
        if (report.invalid && i && row.position.line <= input.rows[i - 1].position.line) {
            throw std::invalid_argument("Invalid rows require distinct ordered source positions");
        }
        bool bad =
            invalid < report.examples.size() && report.examples[invalid].position == row.position;
        invalid += bad;
        if (!result.category) {
            result.issue = Issue::category;
        } else if (bad) {
            result.issue = Issue::invalid;
        } else if (input.grammar.task == T::obb) {
            geo::Quad quad;
            std::copy_n(projection.points.begin() + row.first, 4, quad.begin());
            result.rectangle = geo::from_corners(quad);
            if (!result.rectangle) {
                result.issue = Issue::nonrectangle;
            }
        } else if (input.grammar.task == T::segment &&
                   !simple(std::span(projection.points).subspan(row.first, row.count), scratch)) {
            result.issue = Issue::topology;
        }
    }
    return projection;
}

Plan Export::check(std::span<const Finding> decisions) const {
    return fmt::check(key_, findings_, decisions);
}

uint64_t Export::write(const ExportKey &current, const io::Sink &sink,
                       std::span<const Finding> decisions, const yolo_txt::Limits &limits) const {
    poll(limits.stop);
    check(decisions).require(current);
    return yolo_txt::write(batch_, sink, limits);
}

namespace {

// Each object contributes one row. Points are normalized as they arrive,
// while boxes are collected for the batched conversion after validation.
struct RowWriter {
    const Object &object;
    yolo_txt::Batch &batch;
    std::vector<geo::XYXY> &boxes;
    std::vector<Finding> &findings;
    geo::Size2 extent;
    const yolo_txt::Limits &limits;

    void add(std::string name, Change change, std::string reason, Value before = Presence::unknown,
             std::optional<data::Version> sidecar = {}) {
        findings.push_back({{object.subject, std::move(name)},
                            change,
                            std::move(reason),
                            std::move(before),
                            Presence::absent,
                            {},
                            sidecar});
    }

    // Caller-supplied strings and side data share a byte budget across all rows.
    void copy_losses(uint64_t &remaining) {
        auto charge = [&](size_t bytes) {
            limit(bytes > remaining);
            remaining -= bytes;
        };
        for (const auto &loss : object.losses) {
            if (loss.field.subject != object.subject || loss.change == Change::exact) {
                throw std::invalid_argument("Mismatched additional field loss");
            }
            poll(limits.stop);
            charge(sizeof(Finding));
            charge(loss.field.path.size());
            charge(loss.reason.size());
            charge(loss.units.size());
            for (auto value : {&loss.before, &loss.after}) {
                if (auto text = std::get_if<std::string>(value)) {
                    charge(text->size());
                }
            }
            findings.push_back(loss);
        }
    }

    void metadata() {
        if (object.subject.object) {
            add("object.id", Change::omitted, "Rows have no stable IDs", object.subject.object->id,
                object.identity_map);
        }
        if (object.crowd) {
            add("crowd", Change::omitted, "No crowd flag", *object.crowd);
        }
        if (batch.grammar.scored) {
            if (!object.score) {
                add("score", Change::unresolved, "Missing score");
            }
            batch.scores.push_back(object.score.value_or(0));
        } else if (object.score) {
            add("score", Change::omitted, "Label profile has no score", *object.score);
        }
    }

    void point(geo::Point2 value) {
        auto &row = batch.rows.back();
        limit(row.count >= limits.vertices || batch.points.size() >= limits.points);
        if (!(row.count % 2048)) {
            poll(limits.stop);
        }
        batch.points.push_back({value.x / extent.width, value.y / extent.height});
        ++row.count;
    }

    void detection() {
        if (auto box = std::get_if<geo::XYXY>(&object.geometry)) {
            if (object.box && *object.box != *box) {
                add("bbox", Change::invalid, "Conflicting boxes");
            }
            boxes.push_back(*box);
            return;
        }
        const auto mask = std::get_if<ann::Region>(&object.geometry);
        const auto field = mask ? "mask" : "geometry";
        if (!object.box || (mask && mask->cells.spans().empty())) {
            add(field, Change::unsupported, "No valid detection substitute");
            return;
        }
        add(field, Change::approximated, "Caller-supplied detection proxy");
        boxes.push_back(*object.box);
    }

    void pose() {
        const auto joints = std::get_if<ann::Joints2>(&object.geometry);
        const auto &grammar = batch.grammar;
        const auto third_count = grammar.dimensions == 3 ? grammar.joints : 0;
        if (!joints || !object.box || joints->size() != grammar.joints ||
            object.third.size() != third_count) {
            add("pose", Change::unsupported, "Expected box and all ordered pose columns");
            return;
        }
        boxes.push_back(*object.box);
        for (const auto &joint : *joints) {
            point(joint.point);
        }
        batch.third.insert(batch.third.end(), object.third.begin(), object.third.end());
    }

    void oriented_box() {
        const auto box = std::get_if<geo::OBB>(&object.geometry);
        if (!box || geo::validate(*box) != geo::BoxIssue::none) {
            add("obb", Change::unsupported, "Expected an oriented rectangle");
            return;
        }
        for (auto corner : geo::corners(*box)) {
            point(corner);
        }
    }

    void segment() {
        const auto polygons = std::get_if<geo::Polys>(&object.geometry);
        if (!polygons || polygons->size() != 1 || !polygons->front().holes.empty()) {
            add("polygon", Change::unsupported, "Expected one shell without holes");
            return;
        }
        const auto &shell = polygons->front().shell;
        limit(shell.size() > limits.vertices);
        if (geo::validate(*polygons).issue != geo::PolyIssue::none) {
            add("polygon", Change::invalid, "Invalid topology");
            return;
        }
        for (auto vertex : shell) {
            point(vertex);
        }
    }

    void append(size_t line, const Classes &classes, uint64_t &remaining) {
        copy_losses(remaining);
        metadata();
        const auto id = classes.encode(object.category);
        if (!id) {
            add("category", Change::unresolved, "Unknown class", object.category);
        }
        batch.rows.push_back({id.value_or(0), batch.points.size(), 0, {line, 0, 0}});

        const auto task = batch.grammar.task;
        if (task != T::pose && !object.third.empty()) {
            add("joint.values", Change::unsupported, "Unexpected joint column");
        }
        if ((task == T::obb || task == T::segment) && object.box) {
            add("bbox", Change::omitted, "No independent box column");
        }
        switch (task) {
        case T::detect:
            return detection();
        case T::pose:
            return pose();
        case T::obb:
            return oriented_box();
        case T::segment:
            return segment();
        }
    }
};

} // namespace

Export prepare(ExportKey key, yolo_txt::Grammar grammar, std::span<const Object> objects,
               const Classes &classes, geo::Size2 extent, const yolo_txt::Limits &limits) {
    frame(extent);
    limit(objects.size() > limits.rows);
    (void)yolo_txt::inspect({grammar}, limits);
    constexpr std::array tasks = {Task::detect, Task::segment, Task::obb, Task::pose};
    if (key.target != profile(tasks.at(size_t(grammar.task)), grammar.scored).key) {
        throw std::invalid_argument("Target grammar mismatch");
    }
    Export result(std::move(key), grammar);
    auto &batch = result.batch_;
    batch.rows.reserve(objects.size());
    std::vector<geo::XYXY> boxes;
    if (grammar.task == T::detect || grammar.task == T::pose) {
        boxes.reserve(objects.size());
    }
    uint64_t remaining = limits.bytes;
    for (size_t i = 0; i < objects.size(); ++i) {
        poll(limits.stop);
        RowWriter writer{objects[i], batch, boxes, result.findings_, extent, limits};
        writer.append(i + 1, classes, remaining);
    }

    // Blocked rows may lack required geometry. Normalization needs a complete batch.
    if (std::ranges::any_of(result.findings_,
                            [](auto &f) { return f.severity() == Severity::blocker; })) {
        return result;
    }
    batch.boxes.resize(boxes.size());
    std::array<geo::CXCYWH, 512> scratch;
    for (size_t i = 0; i < boxes.size(); i += scratch.size()) {
        poll(limits.stop);
        auto n = std::min(scratch.size(), boxes.size() - i);
        auto tmp = std::span(scratch).first(n);
        geo::convert(std::span(boxes).subspan(i, n), tmp);
        auto normalized = std::span(batch.boxes).subspan(i, n);
        geo::normalize(tmp, extent, normalized);
        for (size_t j = 0; j < n; ++j) {
            preserve_edges(boxes[i + j], extent, normalized[j]);
        }
    }
    auto options = limits;
    options.examples = objects.size();
    auto report = yolo_txt::inspect(batch, options);
    for (const auto &example : report.examples) {
        result.findings_.push_back({{objects[example.position.line - 1].subject, "row"},
                                    Change::invalid,
                                    "Invalid normalized label"});
    }
    return result;
}

} // namespace didpix::fmt::yolo
