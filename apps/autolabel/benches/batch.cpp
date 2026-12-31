#include "check.hpp"
#include "../tests/fixture.hpp"
#include <didpix/apps/autolabel/batch.hpp>

namespace didpix::apps::autolabel {
namespace {
void StreamBatches(benchmark::State &state) {
    auto n = size_t(state.range(0));
    size_t received = 0;
    Work w{{1, 1},
           n,
           [](size_t i) { return Job{test::ticket(i), 1, 32}; },
           test::live(test::ticket()),
           [](auto group, auto) {
               std::vector<Delivery> r;
               r.reserve(group.size());
               for (auto &t : group) {
                   r.push_back({t, {}});
               }
               return r;
           },
           [&](auto r) {
               received += r.size();
               return Ack::committed;
           }};
    bench::measure(state, n, [&] {
        received = 0;
        auto p = generate(w, {w.plan, n});
        return p.calls == (n + 7) / 8 && received == n;
    });
}

BENCHMARK(StreamBatches)->Arg(10241)->Arg(1000000);
} // namespace
} // namespace didpix::apps::autolabel
