#pragma once

/// @file
/// @brief LabelMe 5.8.1 documents, explicit image evidence and native shape binding.

#include <didpix/fmt/profile.hpp>
#include <didpix/fmt/layout.hpp>
#include <didpix/fmt/ids.hpp>
#include <didpix/fmt/loss.hpp>
#include <didpix/io/reader.hpp>
#include <didpix/io/stream.hpp>
#include <didpix/ann/object.hpp>
#include <didpix/ann/schema.hpp>
#include <didpix/ann/shape.hpp>
#include <didpix/geo/boxes.hpp>
#include <didpix/geo/coords.hpp>
#include <didpix/geo/polys.hpp>
#include <didpix/mask/dense.hpp>
#include <didpix/mask/runs.hpp>
#include <variant>

namespace didpix::fmt::labelme {

inline constexpr std::string_view version = "5.8.1";

/// Describe the supported LabelMe document version and shape conventions.
[[nodiscard]] Profile profile();

struct Limits {
    std::size_t bytes = 128u << 20;
    std::size_t shapes = 1u << 20;
    std::size_t points = 1u << 22;
    std::size_t text = 1u << 20;
    std::size_t binary = 64u << 20;
    std::size_t extensions = 4u << 20;
    std::size_t depth = 64;
    std::size_t values = 1u << 24;
    std::size_t chunk = 65536;
    std::stop_token stop = {};
};

struct Invalid : std::invalid_argument {
    std::string field;
    std::optional<std::size_t> shape;
    std::size_t offset;
    Invalid(std::string field, std::optional<std::size_t> shape = {}, std::size_t offset = 0);
};
enum class Kind { rectangle, polygon, line, linestrip, point, circle, mask };
using Bytes = std::vector<std::byte>;

/// Missing, JSON null and an authored value have distinct meanings.
template <class T>
using Field = std::variant<std::monostate, std::nullptr_t, T>;
using Group = std::variant<std::monostate, std::nullptr_t, std::int64_t, std::string>;
using Flags = std::vector<std::pair<std::string, bool>>;
using Extra = std::vector<std::pair<std::string, std::string>>;

struct Shape {
    Kind kind;
    std::string label;
    std::vector<geo::Point2> points;
    Group group = {};
    Flags flags = {};
    Field<std::string> description = {};
    Field<Bytes> mask = {};
    Extra extra = {};
};

struct Document {
    std::string path;
    mask::Shape extent;
    Field<Bytes> image = {};
    Flags flags = {};
    std::vector<Shape> shapes = {};
    Extra extra = {};
};

/// Image data and cropped masks are opaque encoded bytes. The consumer
/// resolves handles and decodes each selected resource outside this adapter.
[[nodiscard]] Evidence probe(io::Reader input, ResourceKey source, const Limits &limits = {});

/// Parse one bounded document, retaining typed group IDs and extension fields.
[[nodiscard]] Document read(io::Reader input, const Limits &limits = {});

struct Image {
    std::string path;
    mask::Shape extent;
};

struct Sources {
    std::optional<Image> external = {};
    std::optional<mask::Shape> embedded = {};

    /// Required if both versions were resolved. Dimensions alone cannot prove equality.
    std::optional<bool> equivalent = {};
};

/// Verify the external path, dimensions and agreement of embedded and external images.
void verify(const Document &document, const Sources &sources);

/// Each absent/null group is independent. Authored groups match by both
/// label and typed group identifier in first-occurrence order.
[[nodiscard]] std::vector<std::size_t> groups(std::span<const Shape> shapes,
                                              const Limits &limits = {});

/// LabelMe mask endpoints are inclusive, while native windows are half-open.
[[nodiscard]] mask::Window crop(const Shape &shape, mask::Shape extent);

struct Destination {
    Subject subject;
    ann::ShapeId shape;
    ann::Space space;
    std::uint64_t revision;
    std::optional<ann::LandmarkId> landmark = {};
    const mask::Runs *decoded = nullptr;
};

struct Binding {
    std::optional<ann::ClassId> label;
    std::optional<ann::Attachment> attachment;
    std::optional<Finding> finding;
};

/// Preserve unrepresentable source shapes and report the precise field.
/// A circle has no native analytic attachment. No fitting is performed.
[[nodiscard]] Binding attach(const Shape &shape, mask::Shape extent, const Ids &classes,
                             const Scope &scope, const Destination &destination,
                             const Limits &limits = {});

class Export {
public:
    [[nodiscard]] const Plan &plan() const & noexcept { return plan_; }

    const Plan &plan() const && = delete;

    /// Write the checked document only if its source and policy revisions still match.
    [[nodiscard]] std::uint64_t write(const ExportKey &current, const io::Sink &sink,
                                      std::uint64_t *accepted = nullptr) const;

private:
    friend Export check(Document, const Sources &, ExportKey, std::span<const Finding>,
                        std::span<const Finding>, const Limits &);

    Export(Document document, Plan plan, Limits limits)
        : document_(std::move(document)), plan_(std::move(plan)), limits_(limits) {}

    Document document_;
    Plan plan_;
    Limits limits_;
};

/// Validate the shape table, source references and loss decisions before output.
[[nodiscard]] Export check(Document document, const Sources &sources, ExportKey key,
                           std::span<const Finding> findings = {},
                           std::span<const Finding> decisions = {}, const Limits &limits = {});

} // namespace didpix::fmt::labelme
