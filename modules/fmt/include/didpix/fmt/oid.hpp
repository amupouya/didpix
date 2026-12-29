#pragma once

/// @file
/// @brief Open Images V7 CSV tables and label hierarchy. Image and box IDs remain text.

#include <didpix/fmt/profile.hpp>
#include <didpix/fmt/layout.hpp>
#include <didpix/fmt/ids.hpp>
#include <didpix/fmt/loss.hpp>
#include <didpix/io/reader.hpp>
#include <didpix/io/stream.hpp>
#include <didpix/ann/coverage.hpp>
#include <didpix/ann/schema.hpp>
#include <didpix/ann/object.hpp>
#include <didpix/geo/coords.hpp>
#include <didpix/geo/boxes.hpp>

namespace didpix::fmt::oid {

using Text = std::string_view;
using Cells = std::vector<std::string>;
enum class Kind { images, classes, labels, boxes, relations, masks, points };
enum class Flag : int { unknown = -1, no = 0, yes = 1 };

struct Limits {
    std::uint64_t bytes = 64ull << 30;
    std::size_t rows = 1u << 27;
    std::size_t columns = 512;
    std::size_t field = 4u << 20;
    std::size_t chunk = 65536;
    std::size_t tree = 8u << 20;
    std::size_t depth = 64;
    std::stop_token stop = {};
};

struct Invalid : std::invalid_argument {
    std::size_t row;
    std::string field;
    Invalid(std::string field, std::size_t row = 0);
};

/// Describe the columns and capabilities of the chosen Open Images table.
[[nodiscard]] Profile profile(Kind kind);

struct Image {
    Text id, subset;
};

struct Category {
    Text id, name;
};

struct Label {
    Text image, label, source;
    double confidence;
};

struct Box {
    Text image, label, source;
    double confidence;
    geo::XYXY rect;
    Flag occluded, truncated, group, depiction, inside;
};

struct Relation {
    Text image, first, second, predicate;
    geo::XYXY a, b;
};

struct Mask {
    Text image, label, path, box;
    geo::XYXY start;
    std::optional<double> quality;
    Text clicks;
};

struct Point {
    Text image, label, source, text;
    geo::Point2 at;
    Flag answer;
    std::array<std::uint64_t, 3> votes;
};

/// Borrowed views refer to the current CSV row. Retained rows preserve
/// extra columns including author, URLs, clicks, rotations and license.
using Fact = std::variant<Image, Category, Label, Box, Relation, Mask, Point>;

class Columns {
public:
    Columns(Kind kind, std::span<const std::string> header);

    /// Interpret one record using the prepared column order and source row number.
    [[nodiscard]] Fact parse(std::span<const std::string> cells, std::size_t row = 0) const;
    Fact parse(Cells &&, std::size_t = 0) const = delete;

    [[nodiscard]] Kind kind() const noexcept { return kind_; }

private:
    Kind kind_;
    std::size_t size_;
    std::array<std::size_t, 13> at_{};
};

struct Table {
    Kind kind;
    Cells columns;
    std::vector<Cells> rows = {};
    bool header = true;
};

/// Headerless lists use one ImageID or a LabelName, DisplayName pair.
/// Other tables require an explicit header. Each callback borrows one row.
struct Format {
    Kind kind;
    bool header = true;
};

struct Scan {
    Cells columns;
    std::size_t rows = 0;
};

using Receive = std::function<void(std::size_t, const Fact &, std::span<const std::string>)>;

/// Stream facts with the declared header policy and retain scan evidence.
[[nodiscard]] Scan scan(io::Reader input, Format format, const Receive &receive = {},
                        const Limits &limits = {});

/// Materialize the selected table while preserving its source column information.
[[nodiscard]] Table read(io::Reader input, Format format, const Limits &limits = {});

/// Inspect table evidence without selecting a different task on the caller's behalf.
[[nodiscard]] Evidence probe(io::Reader input, Kind kind, ResourceKey source,
                             const Limits &limits = {});

enum class Edge { root, subcategory, part };

struct Node {
    std::string label;
    Edge edge;
    std::optional<std::size_t> parent;
};

/// Preserve repeated labels under different parents and distinguish Part edges.
[[nodiscard]] std::vector<Node> hierarchy(io::Reader input, const Limits &limits = {});

struct Position {
    std::size_t table, row;
    auto operator<=>(const Position &) const = default;
};
enum class Match { unused, missing, unique, ambiguous };

struct Link {
    Match state = Match::unused;
    std::optional<Position> target = {};
};

struct Links {
    Position source;
    Link image = {}, label = {}, second = {}, first_box = {}, second_box = {};
    std::optional<ResourceKey> mask = {};
    Match file = Match::unused;
};

/// Match on original strings and exact normalized boxes. Repeated matches
/// remain ambiguous. A mask's starting box is independent of its pixel bounds.
[[nodiscard]] std::vector<Links> join(std::span<const Table> tables, const Layout *files = nullptr,
                                      const Limits &limits = {});

/// A machine score or an unverified source never establishes a negative.
[[nodiscard]] std::optional<ann::Coverage> coverage(Label label, const Ids &ids,
                                                    const Scope &images, const Scope &classes);

/// Scale normalized box edges into the supplied image coordinate system.
[[nodiscard]] geo::XYXY pixels(const Box &box, geo::Size2 size);

class Export {
public:
    [[nodiscard]] const Plan &plan() const & noexcept { return plan_; }

    const Plan &plan() const && = delete;

    /// Write the checked table against the current source and policy revisions.
    [[nodiscard]] std::uint64_t write(const ExportKey &current, const io::Sink &sink,
                                      std::uint64_t *accepted = nullptr) const;

private:
    friend Export check(Table, ExportKey, std::span<const Finding>, std::span<const Finding>,
                        const Limits &);

    Export(Table table, Plan plan, Limits limits)
        : table_(std::move(table)), plan_(std::move(plan)), limits_(limits) {}

    Table table_;
    Plan plan_;
    Limits limits_;
};

/// Validate the table and resolve required conversion decisions before output.
[[nodiscard]] Export check(Table table, ExportKey key, std::span<const Finding> findings = {},
                           std::span<const Finding> decisions = {}, const Limits &limits = {});

} // namespace didpix::fmt::oid
