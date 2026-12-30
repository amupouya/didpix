#include <didpix/apps/debugger/session.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::debugger {

TEST(Session, ResolveQualifiedSourcesAndCheckCalibration) {
    Session s({{1, 7}, {2, 3}, 4}, {{5, {{8, 3}, 9}, 12}});
    EXPECT_EQ(s.source({3, 9}), (data::Ref{{8, 3}, 9}));
    pipe::RunKey key{7, 1, 3, 0, false, 4, "cpu", 0, {{5, 3, 9, {2, 3}, {pipe::Kind::image}, 12}},
                     {}};
    EXPECT_NO_THROW(s.validate(key));
    key.inputs[0].calibration = 13;
    EXPECT_THROW(s.validate(key), std::invalid_argument);
    EXPECT_THROW((void)s.source({3, 8}), std::invalid_argument);
}

TEST(Session, IndependentOfPortOrderAndRejectAmbiguity) {
    Binding a{0, {{1, 3}, 5}}, b{9, {{1, 4}, 5}};
    EXPECT_TRUE(Session({}, {a, b}).same_inputs(Session({}, {b, a})));
    EXPECT_THROW((void)Session({}, {a, a}), std::invalid_argument);
    b.source.key.dataset = 2;
    EXPECT_THROW((void)Session({}, {a, b}), std::invalid_argument);
    EXPECT_THROW((void)Session({}, {a}, 0), std::length_error);
}

} // namespace didpix::apps::debugger
