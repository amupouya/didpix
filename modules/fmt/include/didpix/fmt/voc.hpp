#pragma once
/// @file
/// @brief Pascal VOC image sets, integer box conventions and indexed sidecars.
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
#include <didpix/mask/dense.hpp>
#include <didpix/mask/runs.hpp>
#include <array>
namespace didpix::fmt::voc {
enum class Year { voc2007, voc2012 };
enum class Task { detection, classification, segmentation };
enum class Convention { one_inclusive, zero_inclusive, zero_half_open };
struct Dialect {
    Year year = Year::voc2012;
    Task task = Task::detection;
    Convention coordinates = Convention::one_inclusive;
};
[[nodiscard]] Profile profile(Dialect dialect = {});
struct Limits {
    std::size_t bytes = 16u << 20, rows = 1u << 20, text = 65536, extensions = 1u << 20, depth = 32,
                runs = 1u << 24, chunk = 65536;
    std::stop_token stop = {};
};
struct Invalid : std::invalid_argument {
    std::string field;
    std::uint64_t line, offset;
    Invalid(std::string field, std::uint64_t line = 0, std::uint64_t offset = 0);
};
using Box = std::array<std::int64_t, 4>;
[[nodiscard]] geo::XYXY pixels(Box box, Convention convention = Convention::one_inclusive);
enum class Rounding { exact, outward, nearest };
/// Deltas are reported in the original pixel space, after converting the
/// serialized integers back to half-open edges. No clipping is performed.
struct Quantized {
    Box wire;
    std::array<double, 4> delta;
};
[[nodiscard]] Quantized project(geo::XYXY box, Convention convention = Convention::one_inclusive,
                                Rounding rounding = Rounding::exact);
/// Retain unknown child elements as inert, individually validated XML.
using Extra = std::vector<std::string>;
struct Object {
    std::string name;
    geo::XYXY box;
    std::optional<std::string> pose = {};
    std::optional<bool> difficult = {}, truncated = {}, occluded = {};
    Extra extra = {}, box_extra = {};
};
struct Document {
    std::string file;
    mask::Shape shape;
    std::optional<std::uint32_t> channels = {};
    std::optional<bool> segmented = {};
    std::vector<Object> objects = {};
    Extra extra = {}, size_extra = {};
};
struct Image {
    std::string file;
    mask::Shape shape;
    std::optional<std::uint32_t> channels = {};
};
[[nodiscard]] std::vector<Evidence> probe(io::Reader input, ResourceKey source,
                                          const Limits &limits = {});
[[nodiscard]] Document read(io::Reader input, Dialect dialect = {}, const Limits &limits = {});
/// Verify the independently supplied image, declared dimensions and flags.
void verify(const Document &document, const Image &image);
struct Binding {
    ann::Object object;
    ann::Attachment shape;
};
/// Resolve an exact scoped class token. No fallback to a display label.
[[nodiscard]] Binding attach(const Object &row, const Ids &classes, const Scope &scope,
                             ann::ObjectKey object, ann::SampleId sample, ann::SchemaVersion schema,
                             ann::ShapeId shape, std::uint64_t revision, ann::Space space);
class Export {
public:
    [[nodiscard]] std::span<const Finding> findings() const & { return findings_; }
    std::span<const Finding> findings() const && = delete;
    [[nodiscard]] Plan check(std::span<const Finding> decisions = {}) const;
    [[nodiscard]] std::uint64_t write(const ExportKey &current, const io::Sink &sink,
                                      std::span<const Finding> decisions = {},
                                      std::uint64_t *accepted = nullptr) const;

private:
    friend Export prepare(const Document &, const Image &, Dialect, ExportKey,
                          std::span<const Subject>, Rounding, std::span<const Finding>,
                          const Limits &);
    Export(ExportKey key, Limits limits) : key_(std::move(key)), limits_(limits) {}
    ExportKey key_;
    Limits limits_;
    std::vector<Finding> findings_;
    std::string xml_;
};
/// Provide subject keys in object order when approving quantization.
[[nodiscard]] Export prepare(const Document &document, const Image &image, Dialect dialect,
                             ExportKey key, std::span<const Subject> subjects = {},
                             Rounding rounding = Rounding::exact,
                             std::span<const Finding> losses = {}, const Limits &limits = {});

enum class Label : int { negative = -1, ignore = 0, positive = 1 };
struct Member {
    std::string stem;
    std::optional<Label> label = {};
    std::uint64_t line = 0, offset = 0;
};
/// Plain ImageSets files carry stems. Per-class files require exactly
/// one signed value, including zero for ignored examples.
[[nodiscard]] std::vector<Member> members(io::Reader input, bool classification = false,
                                          const Limits &limits = {});
[[nodiscard]] std::string members(std::span<const Member> rows, bool classification = false,
                                  const Limits &limits = {});
struct Files {
    std::size_t image;
    std::optional<std::size_t> annotation = {}, classes = {}, objects = {};
};
/// Resolve one declared split against a root-relative inventory. A missing
/// optional object mask is independent of the semantic mask.
[[nodiscard]] std::vector<Files> resolve(const Layout &layout, std::span<const Member> rows,
                                         Dialect dialect, std::string_view suffix = ".jpg",
                                         const Limits &limits = {});

enum class Plane { classes, objects };
struct Layer {
    std::uint8_t index;
    mask::Runs cells;
};
/// Index zero is implicit background. Void (255) has a distinct layer.
struct Indexed {
    Plane plane;
    mask::Shape shape;
    std::vector<Layer> layers;
};
using RGB = std::array<std::uint8_t, 3>;
/// Use the VOC bit-interleaved palette, or supply an injective custom palette.
[[nodiscard]] std::array<RGB, 256> palette();
[[nodiscard]] std::vector<std::uint8_t>
indices(std::span<const RGB> rgb, std::span<const RGB> colors, const Limits &limits = {});
[[nodiscard]] Indexed decode(Plane plane, mask::Shape shape, std::span<const std::uint8_t> pixels,
                             const Limits &limits = {});
[[nodiscard]] std::vector<std::uint8_t> encode(const Indexed &map, const Limits &limits = {});
/// Each observed instance must belong to one nonvoid class. Never use a
/// palette position as a semantic class without the declared mapping.
struct Instance {
    std::uint8_t index;
    ann::ClassId label;
};
[[nodiscard]] std::vector<Instance> associate(const Indexed &classes, const Indexed &objects,
                                              const Classes &labels, const Limits &limits = {});
} // namespace didpix::fmt::voc
