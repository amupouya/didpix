#include <didpix/apps/probe/target.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::probe {

TEST(Target, KnownSignals) {
    auto a = target(Pattern::mixed, 16, 8);
    auto v = a.read();
    EXPECT_EQ(v.flat()[2], std::byte{32});
    EXPECT_EQ(v.flat()[45], std::byte{255});
    auto b = target(Pattern::color, 8, 8);
    EXPECT_EQ(b.read().flat()[3], std::byte{255});
    EXPECT_EQ(b.read().flat()[5], std::byte{0});
    auto c = target(Pattern::intensity, 8, 8);
    EXPECT_EQ(c.read().flat()[22], std::byte{255});
    auto d = target(Pattern::geometry, 8, 8);
    EXPECT_EQ(d.read().flat()[6], std::byte{255});
}

TEST(Target, RejectSmallAndOversizedTargets) {
    EXPECT_THROW((void)target(Pattern::mixed, 7, 9), std::invalid_argument);
    EXPECT_THROW((void)target(Pattern::color, 8, 8, 191), std::length_error);
}

} // namespace didpix::apps::probe
