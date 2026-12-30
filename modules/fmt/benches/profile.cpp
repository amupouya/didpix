#include "check.hpp"
#include <didpix/fmt/profile.hpp>

namespace didpix::fmt {
namespace {
void FindFormatProfiles(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Profile> profiles;
    for (unsigned i = 0; i < n; ++i) {
        profiles.push_back(
            {{"lab", "1", "rows", "image", std::to_string(i)}, "normalized", "edges"});
    }
    Profiles index(profiles);
    bench::measure(state, n, [&] {
        for (auto &p : profiles) {
            if (!index.find(p.key)) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(FindFormatProfiles)->Arg(512)->Arg(8192);
} // namespace
} // namespace didpix::fmt
