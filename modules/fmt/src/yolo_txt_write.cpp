#include "yolo_txt.hpp"
#include <algorithm>
#include <charconv>
#include <cmath>
#include <array>

namespace didpix::fmt::yolo_txt {

namespace {

using namespace detail;

void structure(const Batch &b, const Limits &limits) {
    auto g = b.grammar;
    grammar(g, limits);
    limit(b.rows.size() > limits.rows || b.points.size() > limits.points);
    if (b.boxes.size() != (boxes(g) ? b.rows.size() : 0) ||
        b.third.size() != (g.dimensions == 3 ? b.points.size() : 0) ||
        b.scores.size() != (g.scored ? b.rows.size() : 0)) {
        throw std::invalid_argument("Mismatched YOLO columns");
    }
    size_t at = 0;
    for (auto r : b.rows) {
        limit(r.count > limits.vertices);
        if (r.first != at || r.count > b.points.size() - at ||
            (g.task == Task::detect && r.count) || (g.task == Task::pose && r.count != g.joints) ||
            (g.task == Task::segment && r.count < 3) || (g.task == Task::obb && r.count != 4)) {
            throw std::invalid_argument("Invalid YOLO point range");
        }
        at += r.count;
    }
    if (at != b.points.size()) {
        throw std::invalid_argument("Unclaimed YOLO points");
    }
}

bool unit(double x) {
    return x >= 0 && x <= 1;
}

std::optional<Fault> issue(const Batch &b, size_t i, geo::BoxCheck box) {
    auto g = b.grammar;
    if (boxes(g)) {
        if (box.issue == geo::BoxIssue::nonfinite) {
            return Fault::number;
        }
        if (box.issue != geo::BoxIssue::none) {
            return Fault::extent;
        }
        if (!box.in_bounds.value()) {
            return Fault::outside;
        }
    }
    if (g.scored && !unit(b.scores[i])) {
        return Fault::confidence;
    }
    auto r = b.rows[i];
    for (auto j = r.first; j < r.first + r.count; ++j) {
        auto p = b.points[j];
        if (!std::isfinite(p.x) || !std::isfinite(p.y)) {
            return Fault::number;
        }
        if (!unit(p.x) || !unit(p.y)) {
            return Fault::outside;
        }
        if (g.dimensions == 3) {
            auto v = b.third[j];
            if (g.scored) {
                if (!unit(v)) {
                    return Fault::confidence;
                }
            } else if (v != 0 && v != 1 && v != 2) {
                return Fault::visibility;
            }
        }
    }
    return {};
}

// Use the same formatting path for preflight and delivery so byte limits account for the exact
// serialized numbers.
struct Text {
    const Limits &limits;
    const io::Sink &sink;
    std::string buffer;
    uint64_t sent = 0;
    size_t start = 0;

    template <class T>
    void token(T value) {
        char chars[64];
        auto result = std::to_chars(chars, chars + sizeof chars, value);
        if (result.ec != std::errc{}) {
            throw std::range_error("YOLO token overflow");
        }
        if (buffer.size() != start) {
            buffer += ' ';
        }
        buffer.append(chars, result.ptr);
        limit(buffer.size() - start > limits.line || buffer.size() > limits.bytes - sent);
    }

    void flush() {
        if (buffer.empty()) {
            return;
        }
        poll(limits);
        if (sink) {
            sink(std::as_bytes(std::span(buffer)));
        }
        sent += buffer.size();
        buffer.clear();
    }

    void row(const Batch &b, size_t i) {
        start = buffer.size();
        auto r = b.rows[i];
        token(r.category);
        if (boxes(b.grammar)) {
            auto v = b.boxes[i];
            token(v.cx);
            token(v.cy);
            token(v.w);
            token(v.h);
        }
        for (size_t j = r.first; j < r.first + r.count; ++j) {
            token(b.points[j].x);
            token(b.points[j].y);
            if (b.grammar.dimensions == 3) {
                token(b.third[j]);
            }
        }
        if (b.grammar.scored) {
            token(b.scores[i]);
        }
        limit(buffer.size() >= limits.bytes - sent);
        buffer += '\n';
        if (buffer.size() >= 32768) {
            flush();
        }
    }
};

} // namespace

Report inspect(const Batch &b, const Limits &limits) {
    structure(b, limits);
    Report r;
    r.accepted = b.rows.size();
    std::array<geo::BoxCheck, 512> checks{};
    for (size_t base = 0; base < b.rows.size(); base += checks.size()) {
        poll(limits);
        auto n = std::min(checks.size(), b.rows.size() - base);
        if (boxes(b.grammar)) {
            geo::validate(std::span(b.boxes).subspan(base, n), std::span(checks).first(n),
                          geo::XYXY{0, 0, 1, 1});
        }
        for (size_t j = 0; j < n; ++j) {
            if (auto f = issue(b, base + j, checks[j])) {
                ++r.invalid;
                if (r.examples.size() < limits.examples) {
                    r.examples.push_back({b.rows[base + j].position, *f});
                }
            }
        }
    }
    return r;
}

uint64_t write(const Batch &b, const io::Sink &sink, const Limits &limits) {
    if (!sink) {
        throw std::invalid_argument("Missing YOLO destination");
    }
    auto checked = limits;
    checked.examples = 1;
    auto report = inspect(b, checked);
    if (report.invalid) {
        throw Invalid(report.examples.front());
    }
    Text text{limits, sink, {}};
    for (size_t i = 0; i < b.rows.size(); ++i) {
        text.row(b, i);
    }
    text.flush();
    return text.sent;
}

std::vector<geo::XYXY> pixels(const Batch &b, geo::Size2 extent, const Limits &limits) {
    structure(b, limits);
    if (!boxes(b.grammar)) {
        throw std::invalid_argument("No boxes in this grammar");
    }
    std::vector<geo::XYXY> out(b.rows.size());
    std::array<geo::CXCYWH, 512> scaled;
    if (out.empty()) {
        geo::denormalize(std::span<const geo::CXCYWH>{}, extent, {});
    }
    for (size_t base = 0; base < out.size(); base += scaled.size()) {
        poll(limits);
        auto n = std::min(scaled.size(), out.size() - base);
        auto tmp = std::span(scaled).first(n);
        geo::denormalize(std::span(b.boxes).subspan(base, n), extent, tmp);
        geo::convert(tmp, std::span(out).subspan(base, n));
    }
    return out;
}

} // namespace didpix::fmt::yolo_txt
