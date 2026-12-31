#include "check.hpp"
#include "../tests/fixture.hpp"
#include <didpix/apps/autolabel/inbox.hpp>

namespace didpix::apps::autolabel {
namespace {
void AdmitReplies(benchmark::State &state) {
    auto t = test::ticket();
    Evidence e = test::item(t, 1);
    const auto n = size_t(state.range(0));
    const auto live = test::live(t);
    const ann::Rejections none({});
    bench::measure(state, n, [&] {
        Inbox inbox;
        inbox.open(t);
        for (size_t i = 0; i < n; ++i) {
            auto result = inbox.receive({t, {e}}, live, none);
            if (result.state != (i ? Admission::duplicate : Admission::received)) {
                return false;
            }
        }
        return inbox.size() == 1;
    });
}

BENCHMARK(AdmitReplies)->Arg(100000);
} // namespace
} // namespace didpix::apps::autolabel
