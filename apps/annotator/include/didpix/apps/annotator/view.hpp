#pragma once

/// @file
/// @brief Map pointer gestures and keyboard steps to continuous source pixels.

#include <didpix/geo/maps.hpp>

namespace didpix::apps::annotator {

/// Positions are relative to the viewport, after subtracting the page offset.
/// The image origin is in screen pixels and zoom is screen pixels per source pixel.
class View {
public:
    explicit View(double zoom = 1, geo::Point2 origin = {});
    [[nodiscard]] geo::Point2 source(geo::Point2 screen) const;
    [[nodiscard]] geo::Point2 screen(geo::Point2 source) const;
    [[nodiscard]] View zoom_at(geo::Point2 cursor, double zoom) const;
    [[nodiscard]] View pan(geo::Vec2 delta) const;
    [[nodiscard]] double radius(double screen_pixels) const;
    [[nodiscard]] static View fit(geo::Point2 low, geo::Point2 high, geo::Extent2 viewport);

private:
    double zoom_;
    geo::Point2 origin_;
};

/// Pin the source start on pointer capture. Later scrolling or panning
/// changes only how the current endpoint is mapped.
struct Drag {
    geo::Point2 start;
    static Drag begin(const View &view, geo::Point2 cursor);
    [[nodiscard]] geo::Vec2 delta(const View &view, geo::Point2 cursor) const;
};

} // namespace didpix::apps::annotator
