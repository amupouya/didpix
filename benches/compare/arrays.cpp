#include "driver.hpp"
#include <didpix/tensor/cast.hpp>
#include <didpix/geo/boxes.hpp>
#include <didpix/mask/measure.hpp>
#include <array>
#include <cmath>

namespace comparison {
using namespace didpix;

void arrays(std::string_view task, const Path &input, const Path &output) {
    if (task == "cast") {
        const auto pixels = load<std::byte>(input);
        std::vector<float> values(pixels.size());
        const tensor::Layout layout({pixels.size()});
        const tensor::View src(pixels, tensor::DType::u8, layout);
        const tensor::Writable dst(std::as_writable_bytes(std::span(values)), tensor::DType::f32,
                                   layout);
        serve(output, [&] {
            tensor::cast(src, dst);
            return std::span(values);
        });
    } else if (task == "iou") {
        static_assert(sizeof(geo::XYXY) == 4 * sizeof(double));
        const auto boxes = load<geo::XYXY>(input);
        const auto n = boxes.size();
        if (n > 4096) {
            throw std::length_error("Pair matrix too large");
        }
        std::vector<geo::BoxOverlap> scores(n * n);
        std::vector<double> values(n * n);
        serve(output, [&] {
            geo::overlap_block(boxes, boxes, scores);
            for (size_t i = 0; i < scores.size(); ++i) {
                values[i] = scores[i].iou;
            }
            return std::span(values);
        });
    } else {
        constexpr size_t side = 256, plane = side * side;
        const auto pixels = load<uint8_t>(input);
        if (pixels.size() % plane) {
            throw std::invalid_argument("Partial binary mask");
        }
        std::vector<std::array<double, 7>> values(pixels.size() / plane);
        serve(output, [&] {
            for (size_t i = 0; i < values.size(); ++i) {
                const auto m = mask::measure(
                    mask::dense(std::span(pixels).subspan(i * plane, plane), {side, side}));
                auto &v = values[i];
                v = {};
                if (m.count) {
                    v = {double(m.count),
                         double(m.bounds->begin.x),
                         double(m.bounds->begin.y),
                         double(m.bounds->end.x),
                         double(m.bounds->end.y),
                         m.centroid->x,
                         m.centroid->y};
                }
            }
            return std::span(values);
        });
    }
}
} // namespace comparison
