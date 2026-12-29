#pragma once
/// @file
/// @brief Offline, schema-checked ASAM OpenLABEL 1.0.0 documents.
#include <didpix/fmt/profile.hpp>
#include <didpix/fmt/loss.hpp>
#include <didpix/io/reader.hpp>
#include <didpix/io/stream.hpp>
#include <didpix/geo/coords.hpp>
#include <didpix/geo/boxes.hpp>
#include <didpix/geo/obb.hpp>
#include <didpix/geo/frames.hpp>
#include <didpix/geo/cuboids.hpp>
#include <memory>
#include <variant>

namespace didpix::fmt::openlabel {
using Text = std::string_view;
using Id = std::uint64_t;
struct Limits {
    std::size_t bytes = 128u << 20, depth = 64, values = 1u << 23, field = 16u << 20,
                items = 1u << 22, chunk = 65536;
    std::stop_token stop = {};
};
struct Invalid : std::invalid_argument {
    std::string field;
    explicit Invalid(std::string field);
};
[[nodiscard]] Profile profile();
/// Both endpoints on the wire are inclusive. Checked conversion never wraps.
struct Interval {
    Id first, last;
    [[nodiscard]] std::pair<Id, Id> half_open() const;
    bool operator==(const Interval &) const = default;
};
enum class Kind { object, action, event, context, relation, tag };
struct Ref {
    Kind kind;
    std::string id;
    auto operator<=>(const Ref &) const = default;
};
struct Named {
    std::string name, json;
};
enum class Binding { geometry, evidence, unresolved };
struct Element {
    Ref ref;
    std::string name, type, space, ontology;
    std::vector<Named> resources;
    std::vector<Interval> intervals;
    std::vector<Ref> subjects, objects;
    Binding binding = Binding::evidence;
};
using Geometry = std::variant<std::monostate, geo::XYXY, geo::OBB, geo::Point2, geo::Point3,
                              geo::Cuboid, std::vector<geo::Point2>, std::vector<geo::Point3>>;
struct Datum {
    Ref owner;
    std::optional<Id> frame;
    std::string name, type, space;
    Geometry geometry;
    Binding binding;
    bool closed = false;
};
struct Frame {
    Id index;
    std::vector<Ref> elements;
    std::vector<Named> streams;
    std::optional<std::string> timestamp;
};
struct Coordinate {
    std::string name, parent, type;
};
/// A missing pose stays unresolved. Never assume an identity transform
/// between different coordinate systems merely because they are related.
struct Transform {
    std::string name, source, target;
    std::optional<Id> frame;
    std::optional<geo::Pose> pose;
};
struct Evidence {
    std::string metadata;
    std::vector<Named> ontologies, resources, streams;
    std::vector<Coordinate> coordinates;
    std::vector<Transform> transforms;
    std::vector<Interval> intervals;
    std::vector<Element> elements;
    std::vector<Datum> data;
    std::vector<Frame> frames;
};
namespace detail {
struct Index;
}
class Document {
public:
    /// Exact validated document bytes, including extensions and unsupported data.
    [[nodiscard]] Text json() const &;
    Text json() const && = delete;
    [[nodiscard]] const Evidence &evidence() const &;
    const Evidence &evidence() const && = delete;
    [[nodiscard]] std::optional<std::size_t> find(const Ref &ref) const;
    /// Resolve a rigid path at exactly one frame, without interpolation.
    [[nodiscard]] std::optional<geo::Pose> pose(Text source, Text target,
                                                std::optional<Id> frame = {}) const;

private:
    friend Document read(io::Reader, const Limits &);
    explicit Document(std::shared_ptr<const detail::Index> index) : index_(std::move(index)) {}
    std::shared_ptr<const detail::Index> index_;
};
[[nodiscard]] Document read(io::Reader input, const Limits &limits = {});
/// Atomic replacement of existing values at literal JSON pointers. Revalidate
/// the complete candidate, including cross-references, before returning it.
struct Edit {
    std::string pointer, json;
};
[[nodiscard]] Document edit(const Document &d, std::span<const Edit> changes,
                            const Limits &limits = {});
class Export {
public:
    [[nodiscard]] const Plan &plan() const & noexcept { return plan_; }
    const Plan &plan() const && = delete;
    [[nodiscard]] std::uint64_t write(const ExportKey &current, const io::Sink &sink,
                                      std::uint64_t *accepted = nullptr) const;

private:
    friend Export check(Document, ExportKey, std::span<const Finding>, std::span<const Finding>,
                        const Limits &);
    Export(Document d, Plan p, Limits l) : data_(std::move(d)), plan_(std::move(p)), limits_(l) {}
    Document data_;
    Plan plan_;
    Limits limits_;
};
[[nodiscard]] Export check(Document document, ExportKey key, std::span<const Finding> findings = {},
                           std::span<const Finding> decisions = {}, const Limits &limits = {});
} // namespace didpix::fmt::openlabel
