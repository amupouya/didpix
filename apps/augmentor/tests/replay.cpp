#include <didpix/apps/augmentor/replay.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::augmentor {

TEST(Replay, ReuseRecordedWindowAndThreshold) {
    Source source{{{2, 3}, 4}, 90, 60, img::Format::gray};
    Recipe recipe({1, 1}, {{4, {{Crop{32, 24}}}}, {6, {{Uniform{Parameter::threshold, 30, 200}}}}});
    Sample sample(recipe, source, {9});
    Replay a(sample, source), b(sample, source);
    auto rows = sample.record().choices();
    auto crop = std::get<pipe::CropChoice>(rows[0].draws[2].value).window.value();
    EXPECT_EQ(std::get<pipe::Crop>(std::get<Warp>(a.steps()[0].operation).operation).left,
              int(crop.x));
    EXPECT_EQ(std::get<pipe::Threshold>(std::get<Effect>(b.steps()[1].operation).operation).cutoff,
              std::get<double>(rows[1].draws[2].value));
    EXPECT_EQ(a.output().width, 32);
    EXPECT_EQ(b.output().height, 24);
    EXPECT_EQ(&a.sample().record(), &b.sample().record());
}

TEST(Replay, RejectStaleDataAndExcludeSkippedSteps) {
    Source src{{{2, 3}, 4}, 8, 6, img::Format::rgb};
    Sample s(Recipe({}, {{1, {{Crop{1, 1}}}, 0}}), src, {3});
    Replay r(s, src);
    EXPECT_TRUE(r.steps().empty());
    ++src.ref.key.dataset;
    EXPECT_THROW((void)Replay(s, src), std::invalid_argument);
    src = s.source();
    src.format = img::Format::bgr;
    EXPECT_THROW((void)Replay(s, src), std::invalid_argument);
}

TEST(Replay, ReopenConcreteHostChoicesWithoutRedrawing) {
    Source src{{{1, 2}, 3}, 20, 10, img::Format::gray};
    Recipe recipe({9, 2}, {{8, {{Crop{5, 4}}}}});
    Sample s(recipe, src, {17});
    auto key = s.record().key();
    std::vector<pipe::Resolved> choices(s.record().choices().begin(), s.record().choices().end());
    auto &window = std::get<pipe::CropChoice>(choices[0].draws[2].value).window.value();
    window.x = window.x == 0 ? 1 : 0;
    Sample restored(recipe, src, {17}, pipe::Recording(key, choices));
    Replay replay(restored, src);
    EXPECT_EQ(std::get<pipe::Crop>(std::get<Warp>(replay.steps()[0].operation).operation).left,
              int(window.x));
    EXPECT_THROW((void)Sample(recipe, src, {18}, s.record()), std::invalid_argument);
    window.x = 16;
    EXPECT_THROW((void)Sample(recipe, src, {17}, pipe::Recording(key, choices)),
                 std::invalid_argument);
    choices[0].skipped = true;
    EXPECT_THROW((void)Sample(recipe, src, {17}, pipe::Recording(key, choices)),
                 std::invalid_argument);
}

} // namespace didpix::apps::augmentor
