#include "check.hpp"
#include "../tests/fixture.hpp"
#include <didpix/apps/autolabel/spatial.hpp>

namespace didpix::apps::autolabel {
namespace {
void LabelPoints(benchmark::State &state) {
    auto n = size_t(state.range(0));
    auto t = test::ticket();
    auto s = test::spec(Task::elements);
    s.limits.candidates = n;
    t.profile = std::make_shared<const Profile>(s, *test::schema());
    t.pin.source.sensor = scene::Source{1, 2, 3};
    ann::Elements domain({1, 2, 3}, ann::Element::point, n);
    std::vector<predict::Label> rows;
    rows.reserve(n);
    for (size_t i = 0; i < n; ++i) {
        rows.push_back({n - i - 1, {7, .75, 0}});
    }
    bench::measure(state, n, [&] {
        auto out = group(t, domain, ann::Element::point, rows);
        return out.at(7).selection.ids.size() == n && out.at(7).selection.ids.front() == n - 1;
    });
}

BENCHMARK(LabelPoints)->Arg(1000000);
} // namespace
} // namespace didpix::apps::autolabel
