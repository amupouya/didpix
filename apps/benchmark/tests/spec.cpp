#include "fixture.hpp"
#include <gtest/gtest.h>

namespace didpix::apps::benchmark {
TEST(Spec, ChangedWeightsBehindSameNameAndHybridDevice) {
    auto a = test::spec();
    a.sidecars["table"] = "rev1";
    auto b = a;
    b.sidecars["table"] = "rev2";
    b.device = "cuda:0+cpu";
    EXPECT_EQ(changes(a, b), (std::vector<Axis>{Axis::model, Axis::device}));
    EXPECT_EQ(name(Axis::device), "device");
}

TEST(Spec, RejectsPartialOrUnmatchedConfigurations) {
    auto a = test::spec(), b = a;
    b.threads = 0;
    EXPECT_THROW(validate(b), std::invalid_argument);
    b = a;
    b.scope = Scope::pipeline;
    EXPECT_THROW(validate(b), std::invalid_argument);
    b = a;
    b.profiling = true;
    EXPECT_THROW((void)changes(a, b), std::invalid_argument);
}
} // namespace didpix::apps::benchmark
