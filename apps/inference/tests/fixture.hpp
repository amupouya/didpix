#pragma once
#include <didpix/media/image.hpp>
#include <array>

namespace didpix::apps::inference::test {
/// Two RGB pixels encode one known row for the reshape fixture.
inline img::View pixels() {
    static const media::Image image = [] {
        media::Image item{{2, 1, img::Format::rgb, img::DType::u8}, {img::DType::u8, {1, 2, 3}, 6}};
        auto data = item.pixels.write().flat();
        data[2] = std::byte{2};
        data[3] = data[4] = std::byte{1};
        return item;
    }();
    return image.view();
}
} // namespace didpix::apps::inference::test

#include <didpix/apps/inference/run.hpp>

namespace didpix::apps::inference::test {
inline ann::Schema schema() {
    return {4, {{7, "cat"}, {8, "dog"}}};
}

inline predict::Recipe recipe() {
    return {"model",
            {"pixels", "image", "NHWC"},
            {"boxes", "detections", "BNF"},
            img::Format::rgb,
            {20, 10},
            {img::Axes::hwc, {{0}, {1}, {2}}},
            {"boxes", "detections", {predict::Format::xyxy, true}},
            {{7, .25}, {8, .1}},
            predict::Activation::probability};
}

inline predict::Region region(double score = .75) {
    return {{5, 3}, 0, 1, {7, score, 0}, {1, 1, 6, 6}};
}

inline Batch saved(std::vector<predict::Region> regions = {region()}, Key key = {5, 3, 7, 10}) {
    auto r = recipe();
    predict::Profile p{r,
                       {schema(), r.channels, r.activation},
                       {"model", "cpu", "1", "host", {}, {{"boxes", "detections"}}, {}}};
    predict::Prediction prediction{
        1, 0, {{key.source, key.revision}, {20, 10}, {}}, std::move(regions)};
    return restore(std::move(p), schema(), {key}, {std::move(prediction)});
}
} // namespace didpix::apps::inference::test
