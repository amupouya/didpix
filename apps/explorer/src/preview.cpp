#include <didpix/apps/explorer/preview.hpp>
#include <didpix/img/warp.hpp>
#include <algorithm>
#include <climits>

namespace didpix::apps::explorer {
namespace {

media::Rect window(const data::Slot &slot, const Request &request, std::uint32_t width,
                   std::uint32_t height) {
    if (slot.extent && (slot.extent->width != width || slot.extent->height != height)) {
        throw std::invalid_argument("Source extent changed");
    }
    const auto w = request.window.value_or(media::Rect{0, 0, width, height});
    if (!w.width || !w.height || w.x >= width || w.y >= height || w.width > width - w.x ||
        w.height > height - w.y) {
        throw std::out_of_range("Preview window");
    }
    return w;
}

} // namespace

Link linked(const Page &page, std::size_t row, std::optional<data::Focus> object,
            std::optional<scene::Ref> element, data::Limits limits) {
    const auto &s = page.at(row);
    limits.check(s.slots.size());
    limits.emit(s.slots.size());
    std::size_t bytes = 0;
    limits.charge(bytes, s.slots.size(), sizeof(Source));
    if (object && std::ranges::find(s.labels, *object, &data::Label::focus) == s.labels.end()) {
        throw std::invalid_argument("Unknown object revision");
    }
    Link result{s.ref, object, element, {}};
    result.views.reserve(s.slots.size());
    bool found = !element;
    for (const auto &slot : s.slots) {
        limits.check();
        if (element && slot.source == element->source) {
            found = true;
        }
        result.views.push_back({s.ref.key, slot, s.metadata});
    }
    if (!found) {
        throw std::invalid_argument("Unlinked element source");
    }
    return result;
}

img::View Preview::pixels() const & {
    if (metadata.format == media::Format::tiff) {
        return image.view();
    }
    return image.view().roi(window.x, window.y, window.width, window.height);
}

std::optional<Preview> preview(const Page &page, std::size_t row, Request request, const Open &open,
                               media::Limits limits) {
    limits.checkpoint();
    const auto &s = page.at(row);
    auto slot = s.role(request.role);
    if (!slot || slot->state != data::Availability::available) {
        return {};
    }
    if (slot->modality != data::Modality::image && slot->modality != data::Modality::depth) {
        throw media::Unsupported("Expected an image or depth plane");
    }
    Source source{s.ref.key, *slot, s.metadata};
    auto input = open(source);
    if (!input) {
        return {};
    }
    const media::EncodedImage encoded(*input, limits);
    if (encoded.format() == media::Format::tiff) {
        media::Tiff file(*input, limits);
        const auto info = file.page(request.plane);
        auto w = window(*slot, request, info.width, info.height);
        auto region = file.read(request.plane, w, request.scratch);
        return Preview{source,
                       {media::Format::tiff, info.orientation, {}},
                       w,
                       request.plane,
                       region.blocks,
                       {{w.width, w.height, info.color, info.type}, std::move(region.pixels)}};
    }
    if (request.plane) {
        throw std::out_of_range("Single image has one plane");
    }
    auto meta = media::metadata(encoded);
    auto image = media::decode_image(encoded);
    if (image.info.width > INT_MAX || image.info.height > INT_MAX) {
        throw std::length_error("Image exceeds preview coordinates");
    }
    auto w = window(*slot, request, image.info.width, image.info.height);
    return Preview{source, std::move(meta), w, 0, 1, std::move(image)};
}

Mapping render(const Preview &source, img::Writable output, std::optional<img::Writable> scratch) {
    constexpr Mapping::Matrix identity{1, 0, 0, 0, 1, 0, 0, 0, 1};
    Mapping map{source.window, identity, identity};
    auto pixels = source.pixels();
    const auto orientation = source.metadata.orientation.value_or(1);
    if (orientation < 1 || orientation > 8) {
        throw std::invalid_argument("Invalid preview orientation");
    }
    if (orientation == 1) {
        map.scale = img::resize(pixels, output, img::Sample::area).matrix();
        return map;
    }
    const auto width = orientation >= 5 ? output.rows() : output.cols();
    const auto height = orientation >= 5 ? output.cols() : output.rows();
    if (width != pixels.cols() || height != pixels.rows()) {
        if (!scratch || scratch->cols() != width || scratch->rows() != height) {
            throw std::invalid_argument("Missing preview resize workspace");
        }
        map.scale = img::resize(pixels, *scratch, img::Sample::area).matrix();
        pixels = scratch->read();
    }
    map.orientation = img::orient(pixels, output, orientation).matrix();
    return map;
}

std::vector<std::size_t> overlays(const Preview &preview, std::span<const ann::Attachment> shapes,
                                  data::Limits limits) {
    const auto &slot = preview.source.slot;
    const auto w = preview.window;
    limits.check(shapes.size());
    if (!slot.asset) {
        throw std::invalid_argument("Missing overlay resource");
    }
    std::vector<std::size_t> out;
    std::size_t bytes = 0;
    for (std::size_t i = 0; i < shapes.size(); ++i) {
        limits.check();
        const auto &item = shapes[i];
        if (item.space.resource != slot.asset->id || item.space.view != slot.source ||
            item.space.kind != ann::SpaceKind::edges) {
            throw std::invalid_argument("Mismatched overlay space");
        }
        auto b = ann::bounds(item.geometry);
        if (!b) {
            // An empty planar mask has no bounds. A volume has no implicit plane.
            auto region = std::get_if<ann::Region>(&item.geometry);
            if (region && region->kind != ann::MaskKind::volume) {
                continue;
            }
            throw std::invalid_argument("Projection required for spatial shape");
        }
        // Conservative candidate culling retains degenerate lines and points.
        if (b->x1 >= double(w.x) + w.width || b->y1 >= double(w.y) + w.height || b->x2 < w.x ||
            b->y2 < w.y) {
            continue;
        }
        limits.emit(out.size() + 1);
        limits.charge(bytes, 1, sizeof(std::size_t));
        out.push_back(i);
    }
    return out;
}

} // namespace didpix::apps::explorer
