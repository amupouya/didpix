#pragma once

/// @file
/// @brief DidPix mapping v1. Explicit typed fields, bounded selectors and reversible destinations.

#include <didpix/fmt/profile.hpp>
#include <didpix/fmt/loss.hpp>
#include <didpix/io/reader.hpp>
#include <didpix/io/stream.hpp>
#include <didpix/data/sample.hpp>
#include <didpix/geo/boxes.hpp>
#include <memory>

namespace didpix::fmt::custom {

using Text = std::string_view;
using Strings = std::vector<std::string>;
using Numbers = std::vector<double>;
enum class Format { csv, tsv, json, jsonl };
enum class Type { boolean, integer, id, real, text, labels, numbers };
using Cell = std::variant<Presence, bool, std::int64_t, std::uint64_t, double, std::string, Strings,
                          Numbers>;
enum class Role { attribute, sample, label, geometry, track, frame, space, object };
enum class Order { none, xyxy, xywh, cxcywh, xy, xyz };

struct Limits {
    std::uint64_t bytes = 512u << 20;
    std::size_t rows = 1u << 22;
    std::size_t columns = 512;
    std::size_t field = 4u << 20;
    std::size_t chunk = 65536;
    std::size_t depth = 64;
    std::size_t values = 1u << 23;
    std::size_t document = 64u << 20;
    std::size_t expansion = 4096;
    std::stop_token stop = {};
};

struct Invalid : std::invalid_argument {
    std::string field;
    std::optional<std::size_t> row;
    Invalid(std::string field, std::optional<std::size_t> row = {});
};

/// CSV selectors name header cells. JSON selectors are RFC 6901 pointers
/// relative to a row object. No wildcard, evaluation or implicit expansion.
/// A missing destination means the original path. Empty means read-only.
struct Field {
    std::string name, input;
    Type type;
    Role role = Role::attribute;
    bool required = false;
    std::string units = {}, space = {};
    Order order = Order::none;
    std::optional<std::string> output = {};
};

struct Label {
    std::string id;
    std::optional<std::string> parent = {};
};

struct Spec {
    std::string name;
    data::Version revision;
    Format format;
    std::vector<Field> fields;
    Strings groups = {};
    std::vector<Label> vocabulary = {};

    /// Zero selects comma or tab from the format. Embedded quotes double.
    char delimiter = 0, quote = '"';
    std::string missing = "\\M", null = "\\N", unknown = "\\U";
    bool retain = true;
};

namespace detail {
struct Program;
}

class Mapping {
public:
    explicit Mapping(Spec spec, const Limits &limits = {});

    /// Borrow the field specification used to compile this mapping.
    [[nodiscard]] const Spec &spec() const & noexcept;
    const Spec &spec() const && = delete;

    /// Report whether the mapping can reconstruct its source representation.
    [[nodiscard]] bool invertible() const noexcept;

    /// Resolve a declared field name to its position in a row.
    [[nodiscard]] std::size_t index(Text name) const;

private:
    friend struct detail::Program;
    std::shared_ptr<const detail::Program> program_;
};

/// Describe the custom format associated with the compiled field mapping.
[[nodiscard]] Profile profile(const Mapping &mapping);

/// A retained JSON row preserves unselected nested content. CSV extensions
/// preserve unselected columns by name. Cells follow the declared field order.
struct Row {
    std::vector<Cell> cells;
    std::vector<std::pair<std::string, std::string>> extra = {};
    std::string original = {};
};

using Receive = std::function<void(std::size_t, Row &&)>;

/// Deliver mapped rows incrementally and return the number processed.
[[nodiscard]] std::size_t scan(io::Reader input, const Mapping &mapping,
                               const Receive &receive = {}, const Limits &limits = {});

/// Materialize the mapped rows in source order under the supplied limits.
[[nodiscard]] std::vector<Row> read(io::Reader input, const Mapping &mapping,
                                    const Limits &limits = {});

/// First appearance determines group order, input order determines membership.
[[nodiscard]] std::vector<std::vector<std::size_t>>
groups(std::span<const Row> rows, const Mapping &mapping, const Limits &limits = {});

/// Resolve a many-to-one key in its declared namespace. Duplicate provider
/// identities are ambiguous. Missing references retain their input position.
[[nodiscard]] std::vector<std::optional<std::size_t>>
join(std::span<const Row> left, const Mapping &from, Text foreign, std::span<const Row> right,
     const Mapping &to, Text primary, const Limits &limits = {});

/// Reorder a declared rectangle without converting units or clipping.
[[nodiscard]] geo::XYXY box(const Row &row, const Mapping &mapping, Text field);

class Export {
public:
    [[nodiscard]] const Plan &plan() const & noexcept { return plan_; }

    const Plan &plan() const && = delete;

    /// Emit checked rows only while the export key still matches.
    [[nodiscard]] std::uint64_t write(const ExportKey &current, const io::Sink &sink,
                                      std::uint64_t *accepted = nullptr) const;

private:
    friend Export check(std::vector<Row>, Mapping, ExportKey, std::span<const Finding>,
                        std::span<const Finding>, const Limits &);

    Export(std::vector<Row> rows, Mapping mapping, Plan plan, Limits limits)
        : rows_(std::move(rows)), mapping_(std::move(mapping)), plan_(std::move(plan)),
          limits_(limits) {}

    std::vector<Row> rows_;
    Mapping mapping_;
    Plan plan_;
    Limits limits_;
};

/// Validate the mapping, rows and explicit loss decisions before writing.
[[nodiscard]] Export check(std::vector<Row> rows, Mapping mapping, ExportKey key,
                           std::span<const Finding> findings = {},
                           std::span<const Finding> decisions = {}, const Limits &limits = {});

} // namespace didpix::fmt::custom
