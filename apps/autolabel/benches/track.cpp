#include "check.hpp"
#include "../tests/fixture.hpp"
#include <didpix/apps/autolabel/track.hpp>

namespace didpix::apps::autolabel {
namespace {
void ExtendSequence(benchmark::State &state) {
    auto t = test::ticket();
    auto s = test::spec(Task::track);
    auto n = size_t(state.range(0));
    s.limits.candidates = n;
    t.profile = std::make_shared<const Profile>(s, *test::schema());
    t.pin.context.target = ann::ObjectKey{5, 1};
    t.pin.source.subject.object = data::Focus{4, {5, 1}};
    auto shape = std::make_shared<const ann::Attachment>(
        ann::Attachment{1, {5, 1}, 2, {3}, geo::XYXY{0, 0, 1, 1}});
    ann::Track track(7, 5, {{{0, 0}, 0, shape}});
    std::vector<Association> rows;
    for (size_t i = 1; i <= n; ++i) {
        rows.push_back(
            {i, 7, {{0, int64_t(i)}, int64_t(i), shape, ann::Visibility::visible, false, true}});
    }
    bench::measure(state, n, [&] {
        auto result = extend(t, track, {{0, 0}, 0, 1, n}, rows);
        return result.accepted == n && result.proposal->keys().size() == n + 1;
    });
}

BENCHMARK(ExtendSequence)->Arg(100000);
} // namespace
} // namespace didpix::apps::autolabel
