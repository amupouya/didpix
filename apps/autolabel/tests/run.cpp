#include "fixture.hpp"
#include <didpix/apps/autolabel/run.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::autolabel {
namespace {
Grant permission() {
    auto s = test::spec(Task::detect, Route::hosted);
    s.endpoint = "explicit-service";
    auto p = std::make_shared<const Profile>(s, *test::schema());
    auto a = test::ticket(), b = test::ticket(2);
    a.profile = b.profile = p;
    b.pin.source.snapshot.id = b.pin.source.subject.sample.key.dataset = 2;
    return {p, {a, b}, 1, Deadline::max(), [] { return true; }};
}

TEST(Run, ExplicitGrantAndReorderedResponses) {
    auto g = permission();
    auto live = [&](uint64_t slot) { return g.requests.at(slot - 1).pin; };
    int calls = 0;
    Service send = [&](auto r, auto, auto, auto) {
        ++calls;
        return std::vector<Delivery>{{r[1], {}}, {r[0], {test::item(r[0], 7)}}};
    };
    auto result = hosted(g.requests, 1, g, live, send);
    EXPECT_EQ(result[0].items.at(0).candidate().id, 7u);
    EXPECT_TRUE(result[1].items.empty());
    EXPECT_THROW((void)hosted(g.requests, 2, g, live, send), std::invalid_argument);
    g.expires = Deadline::min();
    EXPECT_THROW((void)hosted(g.requests, 1, g, live, send), std::runtime_error);
    g.expires = Deadline::max();
    g.valid = [] { return false; };
    EXPECT_THROW((void)hosted(g.requests, 1, g, live, send), std::invalid_argument);
    EXPECT_EQ(calls, 1);
}

TEST(Run, NoPartialAdmissionAfterRevocationOrSubstitution) {
    auto g = permission();
    bool revoked = false;
    g.valid = [&] { return !revoked; };
    auto live = [&](uint64_t slot) { return g.requests.at(slot - 1).pin; };
    for (int i = 0; i < 4; ++i) {
        Service send = [&](auto r, auto, auto, auto) {
            std::vector<Delivery> replies{{r[0], {}}, {r[1], {}}};
            if (i == 0) {
                replies.pop_back();
            }
            if (i == 1) {
                replies[1] = replies[0];
            }
            if (i == 2) {
                replies[1].items.push_back(test::item(r[0], 5));
            }
            if (i == 3) {
                revoked = true;
            }
            return replies;
        };
        EXPECT_THROW((void)hosted(g.requests, 1, g, live, send), std::invalid_argument);
    }
}
} // namespace
} // namespace didpix::apps::autolabel
