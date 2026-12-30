#include <didpix/apps/augmentor/batch.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::augmentor {

TEST(Batch, StreamCartesianProductWithReproducibleEvidence) {
    std::array<std::byte, 20> bytes{};
    img::View image({bytes, img::DType::u8, tensor::Layout({4, 5})}, img::Format::gray);
    Input inputs[]{{{{{1, 1}, 1}, image}}, {{{{1, 2}, 1}, image}}};
    Seed seeds[]{{8, 1, 7}, {8, 2, 7}};
    Recipe recipe({}, {{1, {{Crop{2, 2}}}}});
    ann::Schema schema(1, {{1, "car"}});
    ann::Policy policy(1, schema, {});
    std::vector<pipe::Window> windows;
    auto sink = [&](const Variation &v) {
        EXPECT_EQ(v.index, windows.size());
        EXPECT_EQ(v.image.source.ref.key.id, v.index / 2 + 1);
        EXPECT_EQ(v.image.pixels.cols(), 2);
        EXPECT_EQ(v.assessment.seed, seeds[v.index % 2]);
        windows.push_back(
            *std::get<pipe::CropChoice>(v.replay.sample().record().choices()[0].draws[2].value)
                 .window);
    };
    EXPECT_THROW(batch(recipe, inputs, seeds, 1, policy, sink, {.variations = 3}),
                 std::length_error);
    batch(recipe, inputs, seeds, 1, policy, sink, {.variations = 4, .workspace = 4});
    ASSERT_EQ(windows.size(), 4u);
    EXPECT_EQ(windows[0], windows[2]);
    EXPECT_EQ(windows[1], windows[3]);
}

TEST(Batch, StopBetweenVariationsAndPropagateSinkFailure) {
    std::array<std::byte, 1> b{};
    Input input{{{}, img::View({b, img::DType::u8, tensor::Layout({1, 1})}, img::Format::gray)}};
    Seed seeds[]{{7}, {8}};
    ann::Schema schema(1, {{1, "car"}});
    ann::Policy policy(1, schema, {});
    std::stop_source stop;
    size_t count = 0;
    EXPECT_THROW(batch(Recipe({}, {}), {&input, 1}, seeds, 1, policy,
                       [&](auto &) {
                           ++count;
                           stop.request_stop();
                       },
                       {.labels = {.stop = stop.get_token()}}),
                 data::Cancelled);
    EXPECT_EQ(count, 1u);
    EXPECT_THROW(batch(Recipe({}, {}), {&input, 1}, seeds, 1, policy,
                       [](auto &) { throw std::runtime_error("Host failed"); }),
                 std::runtime_error);
}

} // namespace didpix::apps::augmentor
