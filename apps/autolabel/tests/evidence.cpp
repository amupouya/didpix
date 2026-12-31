#include "fixture.hpp"
#include <gtest/gtest.h>

namespace didpix::apps::autolabel {
TEST(Evidence, ImmutableSourceAndClassMapping) {
    auto t = test::ticket();
    auto e = test::item(t, 1);
    EXPECT_EQ(e.payload()->record().object.sample, 42u);
    EXPECT_GT(e.bytes(), sizeof(e));
    ++t.pin.source.asset.revision;
    EXPECT_FALSE(fresh(e.ticket(), test::live(t)));
    ++t.pin.context.schema;
    EXPECT_THROW(validate(t), std::invalid_argument);
    auto changed = test::spec();
    changed.channels[0].label = 9;
    t = test::ticket();
    t.profile = std::make_shared<const Profile>(changed, *test::schema());
    EXPECT_THROW((void)Evidence(t, e.payload()), std::invalid_argument);
}

TEST(Evidence, TypedHandoffOutlivesInferenceAndPreservesRow) {
    auto t = test::ticket();
    auto &c = t.pin.context;
    predict::Region r{{3, 2}, 9, 31, {7, .75, 0}, {1, 1, 4, 4}};
    size_t kept = 0;
    predict::RegionId id{0, 1, 8};
    auto items = predict::suggest_regions(c, c, t.profile->classes(), {3, 2, 0}, {&r, 1},
                                          {&kept, 1}, {&id, 1}, ann::Rejections({}));
    Destination d{8, {2, 0}, 4};
    auto delivery = restore(t, items.items, {&d, 1}, {{3}});
    items.items.clear();
    EXPECT_EQ(delivery.items.at(0).origin().row, 31u);
    EXPECT_EQ(delivery.items.at(0).candidate().payload, 8u);
    EXPECT_THROW((void)restore(t, {}, {&d, 1}, {{3}}), std::invalid_argument);
}
} // namespace didpix::apps::autolabel
