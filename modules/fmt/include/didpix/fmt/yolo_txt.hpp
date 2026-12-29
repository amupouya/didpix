#pragma once

/// @file
/// @brief Normalized YOLO label rows, independent of manifests and datasets.

#include <didpix/io/reader.hpp>
#include <didpix/io/stream.hpp>
#include <didpix/geo/boxes.hpp>
#include <didpix/geo/coords.hpp>
#include <stdexcept>
#include <vector>

namespace didpix::fmt::yolo_txt {

enum class Task { detect, segment, obb, pose };

/// Scores are an explicit trailing column. In scored pose triples the third
/// component is a confidence. For labels it is a visibility code 0, 1 or 2.
struct Grammar {
    Task task = Task::detect;
    std::size_t joints = 0;
    unsigned dimensions = 0;
    bool scored = false;
    bool operator==(const Grammar &) const = default;
};

struct Limits {
    std::size_t rows = 1u << 22;
    std::size_t line = 1u << 20;
    std::size_t vertices = 1u << 16;
    std::size_t points = 1u << 24;
    std::uint64_t bytes = 256u << 20;
    std::size_t examples = 32;
    bool allow_bom = true;
    std::stop_token stop = {};
};

/// One-based line number and zero-based byte position relative to the input cursor.
struct Position {
    std::uint64_t line = 0, offset = 0, length = 0;
    bool operator==(const Position &) const = default;
};
enum class Fault { bom, category, number, columns, extent, outside, visibility, confidence };

struct Issue {
    Position position;
    Fault fault;
};

struct Invalid : std::invalid_argument {
    Issue issue;
    explicit Invalid(Issue issue);
};

struct Row {
    std::uint64_t category;
    std::size_t first = 0, count = 0;
    Position position = {};
};

/// Columnar storage. Boxes occur only in detection and pose. Row ranges
/// partition points and optional pose triples in the same order.
struct Batch {
    Grammar grammar;
    std::vector<Row> rows = {};
    std::vector<geo::CXCYWH> boxes = {};
    std::vector<geo::Point2> points = {};
    std::vector<double> third = {}, scores = {};
};

struct Report {
    std::size_t accepted = 0, rejected = 0, invalid = 0;
    std::uint64_t bytes = 0;
    std::vector<Issue> examples;
};

using Receive = std::function<void(const Batch &)>;

/// Diagnostic scan resynchronizes only at a newline. A finite but invalid
/// row stays in its batch. Rejected syntax has no fabricated placeholders.
/// The callback borrows all columns until it returns.
[[nodiscard]] Report scan(io::Reader input, Grammar grammar, std::size_t batch,
                          const Receive &receive = {}, const Limits &limits = {});

/// Reject malformed syntax immediately, preserving finite outliers verbatim.
[[nodiscard]] Batch read(io::Reader input, Grammar grammar = {}, const Limits &limits = {});

/// Check storage invariants and return semantic issues, including coordinates
/// that place a corner outside the normalized frame.
[[nodiscard]] Report inspect(const Batch &input, const Limits &limits = {});

/// Validate before delivery. No clipping, fitting or implicit rounding.
[[nodiscard]] std::uint64_t write(const Batch &input, const io::Sink &sink,
                                  const Limits &limits = {});

/// Convert a detection or pose batch to half-open edges in original pixels.
[[nodiscard]] std::vector<geo::XYXY> pixels(const Batch &input, geo::Size2 extent,
                                            const Limits &limits = {});

} // namespace didpix::fmt::yolo_txt
