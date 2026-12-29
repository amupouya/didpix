#include "yolo.hpp"
#include <algorithm>
#include <cmath>

namespace didpix::fmt::yolo {
namespace {
using T = yolo_txt::Task;
using namespace detail;
void frame(geo::Size2 s) {
    if (!(s.width > 0 && s.height > 0 && std::isfinite(s.width) && std::isfinite(s.height))) {
        throw std::invalid_argument("Invalid image extent");
    }
}
bool simple(std::span<const geo::Point2> points, geo::Polygon &scratch) {
    scratch.shell.assign(points.begin(), points.end());
    return geo::validate(geo::PolyView(&scratch, 1)).issue == geo::PolyIssue::none;
}
} // namespace
Projection bind(const yolo_txt::Batch &b, const Classes &classes, geo::Size2 s,
                const yolo_txt::Limits &l) {
    frame(s);
    auto options = l;
    // Reuse the codec's diagnostics. A decoded batch has strictly increasing
    // positions, so no second numeric validator or per-record lookup is needed.
    options.examples = b.rows.size();
    auto report = yolo_txt::inspect(b, options);
    size_t invalid = 0;
    Projection p;
    if (!b.boxes.empty()) {
        p.boxes = yolo_txt::pixels(b, s, l);
    }
    p.rows.reserve(b.rows.size());
    p.points.reserve(b.points.size());
    geo::Polygon scratch;
    for (size_t i = 0; i < b.rows.size(); ++i) {
        poll(l.stop);
        auto &row = b.rows[i];
        auto &result = p.rows.emplace_back(Bound{classes.decode(row.category)});
        for (size_t j = row.first; j < row.first + row.count; ++j) {
            if (!(j % 2048)) {
                poll(l.stop);
            }
            auto v = b.points[j];
            p.points.push_back({v.x * s.width, v.y * s.height});
        }
        if (report.invalid && i && row.position.line <= b.rows[i - 1].position.line) {
            throw std::invalid_argument("Invalid rows require distinct ordered source positions");
        }
        bool bad =
            invalid < report.examples.size() && report.examples[invalid].position == row.position;
        invalid += bad;
        if (!result.category) {
            result.issue = Issue::category;
        } else if (bad) {
            result.issue = Issue::invalid;
        } else if (b.grammar.task == T::obb) {
            geo::Quad quad;
            std::copy_n(p.points.begin() + row.first, 4, quad.begin());
            result.rectangle = geo::from_corners(quad);
            if (!result.rectangle) {
                result.issue = Issue::nonrectangle;
            }
        } else if (b.grammar.task == T::segment &&
                   !simple(std::span(p.points).subspan(row.first, row.count), scratch)) {
            result.issue = Issue::topology;
        }
    }
    return p;
}
Plan Export::check(std::span<const Finding> decisions) const {
    return fmt::check(key_, findings_, decisions);
}
uint64_t Export::write(const ExportKey &current, const io::Sink &sink,
                       std::span<const Finding> decisions, const yolo_txt::Limits &l) const {
    poll(l.stop);
    check(decisions).require(current);
    return yolo_txt::write(batch_, sink, l);
}

Export prepare(ExportKey key, yolo_txt::Grammar g, std::span<const Object> objects,
               const Classes &classes, geo::Size2 s, const yolo_txt::Limits &l) {
    frame(s);
    limit(objects.size() > l.rows);
    (void)yolo_txt::inspect({g}, l);
    constexpr std::array tasks = {Task::detect, Task::segment, Task::obb, Task::pose};
    if (key.target != profile(tasks.at(size_t(g.task)), g.scored).key) {
        throw std::invalid_argument("Target grammar mismatch");
    }
    Export result(std::move(key), g);
    auto &batch = result.batch_;
    batch.rows.reserve(objects.size());
    std::vector<geo::XYXY> boxes;
    if (g.task == T::detect || g.task == T::pose) {
        boxes.reserve(objects.size());
    }
    // Bound caller-supplied extension payload independently of the row count.
    uint64_t remaining = l.bytes;
    auto charge = [&](size_t n) {
        limit(n > remaining);
        remaining -= n;
    };
    for (size_t i = 0; i < objects.size(); ++i) {
        poll(l.stop);
        auto &o = objects[i];
        auto add = [&](std::string name, Change change, std::string reason,
                       Value before = Presence::unknown,
                       std::optional<data::Version> sidecar = {}) {
            result.findings_.push_back({{o.subject, std::move(name)},
                                        change,
                                        std::move(reason),
                                        std::move(before),
                                        Presence::absent,
                                        {},
                                        sidecar});
        };
        for (auto &f : o.losses) {
            if (f.field.subject != o.subject || f.change == Change::exact) {
                throw std::invalid_argument("Mismatched additional field loss");
            }
            poll(l.stop);
            charge(sizeof(Finding));
            charge(f.field.path.size());
            charge(f.reason.size());
            charge(f.units.size());
            for (auto v : {&f.before, &f.after}) {
                if (auto text = std::get_if<std::string>(v)) {
                    charge(text->size());
                }
            }
            result.findings_.push_back(f);
        }
        if (o.subject.object) {
            add("object.id", Change::omitted, "Rows have no stable IDs", o.subject.object->id,
                o.identity_map);
        }
        if (o.crowd) {
            add("crowd", Change::omitted, "No crowd flag", *o.crowd);
        }
        if (o.score && !g.scored) {
            add("score", Change::omitted, "Label profile has no score", *o.score);
        }
        if (!o.score && g.scored) {
            add("score", Change::unresolved, "Missing score");
        }
        if (g.scored) {
            batch.scores.push_back(o.score.value_or(0));
        }
        auto id = classes.encode(o.category);
        if (!id) {
            add("category", Change::unresolved, "Unknown class", o.category);
        }
        auto &row = batch.rows.emplace_back(
            yolo_txt::Row{id.value_or(0), batch.points.size(), 0, {i + 1, 0, 0}});
        auto point = [&](geo::Point2 v) {
            limit(row.count >= l.vertices || batch.points.size() >= l.points);
            if (!(row.count % 2048)) {
                poll(l.stop);
            }
            batch.points.push_back({v.x / s.width, v.y / s.height});
            ++row.count;
        };
        if (g.task != T::pose && !o.third.empty()) {
            add("joint.values", Change::unsupported, "Unexpected joint column");
        }
        if (g.task == T::detect) {
            auto box = std::get_if<geo::XYXY>(&o.geometry);
            auto mask = std::get_if<ann::Region>(&o.geometry);
            if (box) {
                if (o.box && *o.box != *box) {
                    add("bbox", Change::invalid, "Conflicting boxes");
                }
                boxes.push_back(*box);
            } else if (!o.box || (mask && mask->cells.spans().empty())) {
                add(mask ? "mask" : "geometry", Change::unsupported,
                    "No valid detection substitute");
            } else {
                add(mask ? "mask" : "geometry", Change::approximated,
                    "Caller-supplied detection proxy");
                boxes.push_back(*o.box);
            }
        } else if (g.task == T::pose) {
            auto joints = std::get_if<ann::Joints2>(&o.geometry);
            if (!joints || !o.box || joints->size() != g.joints ||
                o.third.size() != (g.dimensions == 3 ? g.joints : 0)) {
                add("pose", Change::unsupported, "Expected box and all ordered pose columns");
            } else {
                boxes.push_back(*o.box);
                for (auto &j : *joints) {
                    point(j.point);
                }
                batch.third.insert(batch.third.end(), o.third.begin(), o.third.end());
            }
        } else {
            if (o.box) {
                add("bbox", Change::omitted, "No independent box column");
            }
            if (g.task == T::obb) {
                if (auto box = std::get_if<geo::OBB>(&o.geometry);
                    box && geo::validate(*box) == geo::BoxIssue::none) {
                    for (auto v : geo::corners(*box)) {
                        point(v);
                    }
                } else {
                    add("obb", Change::unsupported, "Expected an oriented rectangle");
                }
            } else {
                auto p = std::get_if<geo::Polys>(&o.geometry);
                if (!p || p->size() != 1 || !p->front().holes.empty()) {
                    add("polygon", Change::unsupported, "Expected one shell without holes");
                } else {
                    limit(p->front().shell.size() > l.vertices);
                    if (geo::validate(*p).issue != geo::PolyIssue::none) {
                        add("polygon", Change::invalid, "Invalid topology");
                    } else {
                        for (auto v : p->front().shell) {
                            point(v);
                        }
                    }
                }
            }
        }
    }
    if (std::ranges::any_of(result.findings_,
                            [](auto &f) { return f.severity() == Severity::blocker; })) {
        return result;
    }
    batch.boxes.resize(boxes.size());
    std::array<geo::CXCYWH, 512> scratch;
    for (size_t i = 0; i < boxes.size(); i += scratch.size()) {
        poll(l.stop);
        auto n = std::min(scratch.size(), boxes.size() - i);
        auto tmp = std::span(scratch).first(n);
        geo::convert(std::span(boxes).subspan(i, n), tmp);
        geo::normalize(tmp, s, std::span(batch.boxes).subspan(i, n));
    }
    auto options = l;
    options.examples = objects.size();
    auto report = yolo_txt::inspect(batch, options);
    for (auto &e : report.examples) {
        result.findings_.push_back({{objects[e.position.line - 1].subject, "row"},
                                    Change::invalid,
                                    "Invalid normalized label"});
    }
    return result;
}
} // namespace didpix::fmt::yolo
