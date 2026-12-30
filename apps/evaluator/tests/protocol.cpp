#include <didpix/apps/evaluator/protocol.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::evaluator {

TEST(Protocol, PinUnitsAndVocabulary) {
    Protocol p{{2, 1}, {0, 8}};
    p.validate();
    EXPECT_TRUE(p.accepts(0));
    EXPECT_FALSE(p.accepts(1));
    EXPECT_EQ(p.units(), Units::pixels);
    p.geometry = Geometry::volume;
    EXPECT_THROW(p.validate(), std::invalid_argument);
    p.frame = geo::Frame{3, .001};
    p.validate();
    EXPECT_EQ(p.units(), Units::frame);
    auto top = p;
    top.geometry = Geometry::bird_eye;
    EXPECT_NE(top, p);
    top.frame->meters_per_unit = 0;
    EXPECT_THROW(top.validate(), std::invalid_argument);
}

TEST(Protocol, RejectAmbiguousClassesAndDegenerateCutoffs) {
    Protocol p{{1, 1}, {2, 2}};
    EXPECT_THROW(p.validate(), std::invalid_argument);
    p.classes = {1, 2};
    p.matching.overlap = 0;
    EXPECT_THROW(p.validate(), std::invalid_argument);
    p.matching.overlap = .5;
    p.matching.confidence = 1.2;
    EXPECT_THROW(p.validate(), std::invalid_argument);
}

} // namespace didpix::apps::evaluator
