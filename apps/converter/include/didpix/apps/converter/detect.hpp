#pragma once

/// @file
/// @brief Prepare YOLO detection labels and explicit per-object loss evidence.

#include <didpix/apps/converter/mapping.hpp>
#include <didpix/apps/converter/source.hpp>
#include <didpix/fmt/yolo.hpp>
#include <didpix/geo/boxes.hpp>

namespace didpix::apps::converter {

/// The key pins the COCO document, explicit selection, vocabulary, output
/// resources, prepared revision and exactly one row identity sidecar.
struct Request {
    Image image;
    std::string path;
    fmt::ExportKey key;
    bool operator==(const Request &) const = default;
};

/// Persist alongside labels, including an entry for an empty image.
struct Sidecar {
    Request request;
    std::string file;
    uint32_t width, height;
    std::optional<uint64_t> license;
    fmt::coco::Fields attributes;
    std::vector<Link> rows;
};

/// Region bounds remain the default. Authored boxes explicitly omit any
/// segmentation, recording a decision for every affected object.
enum class Bounds { region, authored };

struct Options {
    /// Optional per-annotation split choices in the source's physical order.
    std::span<const std::optional<ann::ClassId>> choices = {};
    data::Limits limits = {.rows = 1u << 20, .bytes = 256u << 20, .output = 1u << 20};
    fmt::rle::Limits mask = {};
    Bounds bounds = Bounds::region;
};

namespace detail {
struct Preview;
}

/// A prepared export owns its evidence. Only a checked plan can deliver it.
class Detection {
public:
    [[nodiscard]] const Sidecar &identity() const & noexcept { return identity_; }

    const Sidecar &identity() const && = delete;

    [[nodiscard]] std::span<const geo::XYXY> boxes() const & noexcept { return boxes_; }

    std::span<const geo::XYXY> boxes() const && = delete;

    [[nodiscard]] std::span<const fmt::Finding> findings() const & noexcept {
        return labels_.findings();
    }

    std::span<const fmt::Finding> findings() const && = delete;

private:
    friend class Plan;
    friend struct detail::Preview;

    Detection(Sidecar identity, std::vector<geo::XYXY> boxes, fmt::yolo::Export labels)
        : identity_(std::move(identity)), boxes_(std::move(boxes)), labels_(std::move(labels)) {}

    Sidecar identity_;
    std::vector<geo::XYXY> boxes_;
    fmt::yolo::Export labels_;
};

/// Build an immutable preview for one COCO image. By default a segmentation
/// takes priority over its authored bbox. No coordinates are clipped.
[[nodiscard]] Detection detect(const Source &source, const Mapping &mapping, Request request,
                               const Options &options = {});

/// Build one request per image, including negatives. The callback borrows the
/// image only for the call. Requests and results follow ascending catalog ID. Choices
/// concatenate each image's physical rows in that same order. Budgets apply to the
/// whole selection. Only the current decode batch retains region payloads.
using RequestFor = std::function<Request(const fmt::coco::Image &)>;
/// Consume owned previews as they become available. Discard any accepted
/// prefix on failure. Only a complete, approved selection may enter staging.
using ReceiveDetection = std::function<void(Detection)>;
void detect_all(const Source &source, const Mapping &mapping, const RequestFor &request,
                const ReceiveDetection &receive, const Options &options = {});
} // namespace didpix::apps::converter
