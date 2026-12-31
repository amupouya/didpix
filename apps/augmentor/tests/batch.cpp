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

TEST(Batch, CollectOwnsPaddedOriginalsAndBoundsTheWholePage) {
    std::array<std::byte, 5> b{std::byte{1}, std::byte{2}, std::byte{88}, std::byte{3},
                               std::byte{4}};
    img::View image({b, img::DType::u8, tensor::Layout({2, 2}, {3, 1})}, img::Format::gray);
    Input input{{{{1, 2}, 3}, image}};
    Seed seeds[]{{7}, {8}};
    ann::Schema schema(1, {{1, "car"}});
    ann::Policy policy(1, schema, {});
    Recipe identity({}, {});
    EXPECT_THROW((void)collect(identity, {&input, 1}, seeds, 1, policy, 7), std::length_error);
    auto page = collect(identity, {&input, 1}, seeds, 1, policy, 8, {.workspace = 0});
    b.fill(std::byte{0});
    ASSERT_EQ(page.size(), 2u);
    EXPECT_NE(page[0].image().bytes().data(), page[1].image().bytes().data());
    for (size_t i = 0; i < 2; ++i) {
        auto view = page[i].image();
        EXPECT_EQ(view.step(), 2u);
        EXPECT_EQ(view.row(0)[0], std::byte{1});
        EXPECT_EQ(view.row(1)[1], std::byte{4});
        EXPECT_EQ(page[i].assessment.seed, seeds[i]);
        EXPECT_EQ(page[i].evidence.source.ref, input.original.ref);
    }
}

TEST(Batch, CollectWritesTheLastCropDirectlyAndKeepsEachMapping) {
    std::array<uint8_t, 9> b{1, 2, 3, 4, 5, 6, 7, 8, 9};
    img::View image({std::as_bytes(std::span(b)), img::DType::u8, tensor::Layout({3, 3})},
                    img::Format::gray);
    Input input{{{{1, 2}, 3}, image}};
    Seed seeds[]{{7}, {8}};
    ann::Schema schema(1, {{1, "car"}});
    ann::Policy policy(1, schema, {});
    Recipe recipe({},
                  {{1, {{Warp{pipe::Crop{1, 0}, 2, 2}}}}, {2, {{Warp{pipe::Crop{0, 1}, 2, 1}}}}});
    auto page = collect(recipe, {&input, 1}, seeds, 1, policy, 4, {.workspace = 4});
    ASSERT_EQ(page.size(), 2u);
    for (auto &item : page) {
        EXPECT_EQ(item.maps.size(), 2u);
        EXPECT_EQ(item.image().row(0)[0], std::byte{5});
        EXPECT_EQ(item.image().row(0)[1], std::byte{6});
    }
    EXPECT_THROW((void)collect(recipe, {&input, 1}, seeds, 1, policy, 4, {.workspace = 3}),
                 std::length_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)collect(recipe, {&input, 1}, seeds, 1, policy, 4,
                               {.labels = {.stop = stop.get_token()}}),
                 data::Cancelled);
}

} // namespace didpix::apps::augmentor
