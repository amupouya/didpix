#include <didpix/apps/playground/run.hpp>
#include <gtest/gtest.h>

#include <cstring>

namespace didpix::apps::playground {

TEST(Run, InspectCropThresholdAndTerminalNormalization) {

    std::uint8_t raw[]{1, 10, 50, 5, 21, 30};
    img::View image({std::as_bytes(std::span(raw)), img::DType::u8, tensor::Layout({2, 3})},
                    img::Format::gray);
    Recipe recipe({1, 3}, {{1, Warp{pipe::Crop{1, 0}, 2, 2}},
                           {2, Effect{pipe::Threshold{img::Threshold::fixed, 20}}},
                           {3, pipe::Packing{img::Axes::chw, {{0, 2, -1}}}}});
    std::vector<data::Id> order;
    auto r = run(Plan(recipe, describe(image)), {{{1, 5}, 2}, image},
                 [&](const Record &step, const tensor::View &v) {
                     order.push_back(step.id);
                     if (step.id == 1) {
                         EXPECT_EQ(v.flat()[0], std::byte{10});
                     }
                 });
    EXPECT_EQ(order, (std::vector<data::Id>{1, 2, 3}));
    EXPECT_EQ(r.records()[1].cutoff, 20);
    ASSERT_TRUE(r.records()[0].placement);
    std::array<float, 4> values;
    std::memcpy(values.data(), r.view().flat().data(), sizeof(values));
    EXPECT_EQ(values, (std::array<float, 4>{-1, 509, 509, 509}));
    EXPECT_THROW((void)r.image(), std::logic_error);
    EXPECT_EQ(raw[2], 50);
}

TEST(Run, IdentitySkipsRowPaddingAndHonorsCancellation) {
    std::array<std::byte, 6> b{std::byte{5}, std::byte{6}, std::byte{99}, std::byte{7},
                               std::byte{8}};
    img::View image({b, img::DType::u8, tensor::Layout({2, 2}, {3, 1})}, img::Format::gray);
    Plan p(Recipe({}), describe(image));
    auto r = run(p, {{}, image});
    EXPECT_EQ(r.image().bytes().size(), 4u);
    EXPECT_EQ(r.image().row(1)[0], std::byte{7});
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)run(p, {{}, image}, {}, stop.get_token()), data::Cancelled);
}

} // namespace didpix::apps::playground
