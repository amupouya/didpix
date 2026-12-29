#pragma once

/// @file
/// @brief Demand-driven previews and source-preserving links between observations.

#include <didpix/apps/explorer/page.hpp>
#include <didpix/ann/shape.hpp>
#include <didpix/media/image.hpp>
#include <didpix/media/meta.hpp>
#include <didpix/media/seq.hpp>
#include <didpix/media/tiff.hpp>
#include <didpix/scene/attr.hpp>
#include <didpix/scene/cloud.hpp>
#include <array>

namespace didpix::apps::explorer {

/// The host keys its pixel cache by source and request. Annotation revisions
/// are separate, so a relabel does not invalidate unchanged image bytes.
struct Source {
    data::Key sample;
    data::Slot slot;
    std::optional<data::Version> metadata;
    bool operator==(const Source &) const = default;
};

/// The optional original element belongs to its source sensor, even when
/// displaying another camera. Missing observations remain in the returned list.
struct Link {
    data::Ref sample;
    std::optional<data::Focus> object;
    std::optional<scene::Ref> element;
    std::vector<Source> views;
};

[[nodiscard]] Link linked(const Page &page, std::size_t row, std::optional<data::Focus> object = {},
                          std::optional<scene::Ref> element = {}, data::Limits limits = {});

/// The original point and its voxel remain addressable after downsampling.
struct Voxel {
    scene::Point representative;
    std::size_t group, contributors;
};

/// Read only visible group indices from a prepared scene preview. Validate all
/// contributors against the linked cloud sensors before returning a result.
[[nodiscard]] std::vector<Voxel> cloud(const Link &link, const scene::Preview &source,
                                       std::span<const std::size_t> visible,
                                       data::Limits limits = {});

struct Request {
    data::Id role = 0;
    std::optional<media::Rect> window;
    std::size_t plane = 0, scratch = 16u << 20;
};

/// Pixel edges are in the original encoded frame. TIFF stores just the window.
/// Other still codecs decode one bounded image, then expose a borrowed crop.
struct Preview {
    Source source;
    media::Metadata metadata;
    media::Rect window;
    std::size_t plane, blocks;
    media::Image image;

    [[nodiscard]] img::View pixels() const &;
    img::View pixels() const && = delete;
};

/// The host opens the exact source once. Its memory must survive synchronous decoding.
using Open = std::function<media::OpenFrame::result_type(const Source &)>;

/// A missing or unavailable view returns nullopt. Corrupt input, unsupported
/// codecs, invalid windows, cancellation and limit violations propagate.
[[nodiscard]] std::optional<Preview> preview(const Page &page, std::size_t row, Request request,
                                             const Open &open, media::Limits limits = {});

/// Subtract the window origin, then apply these row-major pixel-edge maps in order.
struct Mapping {
    media::Rect window;
    using Matrix = std::array<double, 9>;
    Matrix scale, orientation;
};

/// Render from raw pixels each time. For a resized, rotated preview supply a
/// disjoint scratch image with the pre-orientation output dimensions.
[[nodiscard]] Mapping render(const Preview &source, img::Writable output,
                             std::optional<img::Writable> scratch = {});

/// Return indices into one pinned document's source-space attachments. Keep
/// masks, holes and object IDs intact. Spatial objects need a projected layer.
[[nodiscard]] std::vector<std::size_t>
overlays(const Preview &preview, std::span<const ann::Attachment> shapes, data::Limits limits = {});

} // namespace didpix::apps::explorer
