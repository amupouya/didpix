#include "check.hpp"
#include "../tests/fixture.hpp"
#include <didpix/apps/autolabel/local.hpp>

namespace didpix::apps::autolabel {
namespace {
void LocalPreflight(benchmark::State &state) {
    auto s = test::spec(Task::classify, Route::local);
    s.limits.items = state.range(0);
    auto p = std::make_shared<const Profile>(s, *test::schema());
    std::vector<Ticket> requests;
    for (size_t i = 0; i < s.limits.items; ++i) {
        auto t = test::ticket(i);
        t.profile = p;
        requests.push_back(t);
    }
    auto live = test::live(requests.front());
    bench::measure(state, requests.size(), [&] {
        detail::check(requests, p, Route::local);
        detail::current(requests, live, {});
        return requests.size() == s.limits.items;
    });
}

BENCHMARK(LocalPreflight)->Arg(8)->Arg(8192);
} // namespace
} // namespace didpix::apps::autolabel
