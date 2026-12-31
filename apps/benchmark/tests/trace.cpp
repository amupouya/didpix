#include <didpix/apps/benchmark/trace.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::benchmark {
TEST(Trace, OverlapAndIndependentDeviceEpoch) {
    Trace t;
    t.record({Stage::read, 0, 9});
    t.record({Stage::prepare, 2, 10});
    t.record({Stage::execute, 3100, 3104, Clock::device});
    EXPECT_NO_THROW(t.check(10));
    EXPECT_FALSE(t.at(Stage::upload));
    EXPECT_EQ(t.at(Stage::execute)->end, 3104u);
    EXPECT_THROW(t.check(9), std::invalid_argument);
    EXPECT_THROW(t.record({Stage::read, 4, 5}), std::invalid_argument);
    EXPECT_THROW(t.record({Stage::deliver, 9, 2}), std::invalid_argument);
}

TEST(Trace, PartialReceiptsAndWrappedTimesAreInvalid) {
    Observation o;
    o.count = 2;
    o.receipts = {{Status::done, 3}};
    EXPECT_THROW(validate(o, 4), std::invalid_argument);
    o.receipts.push_back({Status::dropped});
    EXPECT_NO_THROW(validate(o, 4));
    o.start = UINT64_MAX;
    o.elapsed = 1;
    EXPECT_THROW(validate(o, UINT64_MAX), std::invalid_argument);
}
} // namespace didpix::apps::benchmark
