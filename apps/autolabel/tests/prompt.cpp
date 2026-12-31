#include "fixture.hpp"
#include <didpix/apps/autolabel/prompt.hpp>
#include <gtest/gtest.h>
#include <future>

namespace didpix::apps::autolabel {
TEST(Prompt, CropPolarityUndoAndBranchStayOnTarget) {
    auto s = test::spec(Task::refine);
    s.prompts = {true, true};
    Prompts p(test::ticket().pin.source, std::make_shared<const Profile>(s, *test::schema()),
              {10, 10});
    p.add(predict::Click{{3, 4}, false});
    p.add(geo::XYXY{2, 3, 7, 8});
    pipe::Path path({3, 2}, {10, 10}, {{1, pipe::crop_map({10, 10}, {6, 5}, 2, 3)}});
    const auto g = p.guidance(path);
    EXPECT_EQ(g.clicks.at(0).point, (geo::Point2{1, 1}));
    EXPECT_FALSE(g.clicks.at(0).positive);
    EXPECT_TRUE(p.undo());
    EXPECT_FALSE(p.current().box);
    EXPECT_TRUE(p.redo());
    EXPECT_TRUE(p.undo());
    p.add(predict::Click{{4, 4}, true});
    EXPECT_FALSE(p.redo());
    EXPECT_THROW(p.add(std::string("cat")), std::invalid_argument);
    EXPECT_EQ(p.generation(), 6u);
    EXPECT_THROW((void)p.guidance({{3, 3}, {10, 10}, {}}), std::invalid_argument);
}

TEST(Prompt, SharedEncodeLeasesInvalidationAndCancellation) {
    Features f(8);
    FeatureKey k{test::ticket().pin.source, {{3, 2}, "encoder", "prep"}, "full"};
    std::atomic<int> calls = 0;
    auto encode = [&](predict::Embedding &e) {
        ++calls;
        e.replace(k.encoder,
                  std::make_shared<const tensor::Tensor>(tensor::DType::f32, tensor::Shape{2}, 8));
    };
    auto other = std::async(std::launch::async, [&] { return f.acquire(k, encode); });
    auto a = f.acquire(k, encode);
    EXPECT_EQ(a, other.get());
    EXPECT_EQ(calls, 1);
    k.support = "crop";
    EXPECT_THROW((void)f.acquire(k, encode), std::length_error);
    a.reset();
    EXPECT_THROW((void)f.acquire(k,
                                 [&](auto &e) {
                                     encode(e);
                                     f.invalidate();
                                 }),
                 std::runtime_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)f.acquire(k, encode, stop.get_token()), std::runtime_error);
    EXPECT_TRUE(f.acquire(k, encode));
    EXPECT_EQ(calls, 3);
}
} // namespace didpix::apps::autolabel
