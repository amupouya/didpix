#include "check.hpp"
#include "../tests/fixture.hpp"
#include <didpix/apps/autolabel/run.hpp>

namespace didpix::apps::autolabel {
namespace {
void HostedAdmission(benchmark::State &state) {
    auto s = test::spec(Task::detect, Route::hosted);
    s.endpoint = "loopback";
    s.limits.items = state.range(0);
    auto p = std::make_shared<const Profile>(s, *test::schema());
    Grant grant{p, {}, 1, Deadline::max(), [] { return true; }};
    for (size_t i = 0; i < s.limits.items; ++i) {
        auto t = test::ticket(i);
        t.profile = p;
        grant.requests.push_back(t);
    }
    auto live = test::live(grant.requests.front());
    Service reply = [](auto r, auto, auto, auto) {
        std::vector<Delivery> out;
        out.reserve(r.size());
        for (auto it = r.rbegin(); it != r.rend(); ++it) {
            out.push_back({*it, {}});
        }
        return out;
    };
    bench::measure(state, s.limits.items, [&] {
        auto out = hosted(grant.requests, 1, grant, live, reply);
        return out.size() == s.limits.items && out.front().ticket.slot == 0;
    });
}

BENCHMARK(HostedAdmission)->Arg(8)->Arg(8192);
} // namespace
} // namespace didpix::apps::autolabel
