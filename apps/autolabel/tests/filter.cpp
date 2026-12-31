#include <didpix/apps/autolabel/filter.hpp>
#include "fixture.hpp"
#include <gtest/gtest.h>

namespace didpix::apps::autolabel {
TEST(Filter, ReportsMissingRowsAndPreservesSuppressionWitnesses) {
    auto spec = test::spec();
    EXPECT_EQ(select(Profile(spec, *test::schema()), {}, 1).required, Recovery::rerun);
    spec.retention = Retention::raw;
    Profile p(spec, *test::schema());
    Filter low{{.confidence = .2}};
    EXPECT_EQ(select(p, {}, 1, low).required, Recovery::decode);
    std::array values{0.f, 0.f,  1.f, 1.f, .5f, 0.f, 0.f, 0.f,  1.f,
                      1.f, .75f, 0.f, 1.f, 1.f, 2.f, 2.f, .25f, 0.f};
    auto rows = decode(p, {values, 3, 6}, {predict::Format::xyxy, true}, {{3, 2}, {2, 2}, {}});
    auto out = select(p, rows, 1, {{.classes = {{7, .5}}}});
    EXPECT_EQ(out.rows.below, (std::vector<size_t>{2}));
    EXPECT_EQ(out.rows.selection.kept, (std::vector<size_t>{1}));
    EXPECT_EQ(out.rows.selection.suppressed.at(0).removed, 0u);
    EXPECT_THROW((void)select(p, rows, 1, {{.classes = {{88, .5}}}}), std::invalid_argument);
}
} // namespace didpix::apps::autolabel
