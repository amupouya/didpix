#include "check.hpp"
#include <didpix/data/group.hpp>

namespace didpix::data {
namespace {
void IndexVideoMembership(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Ref> keys;
    std::vector<Membership> facts;
    for (unsigned i = 0; i < n; ++i) {
        keys.push_back({{1, i}, 1});
        facts.push_back({{Relation::video, 0, i / 16}, keys.back(), i + 1});
    }
    bench::measure(state, n, [&] {
        Groups groups(keys, facts);
        return groups.members({Relation::video, 0, n / 16 - 1}).size() == 16 &&
               groups.groups(keys.front()).size() == 1;
    });
}

BENCHMARK(IndexVideoMembership)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::data
