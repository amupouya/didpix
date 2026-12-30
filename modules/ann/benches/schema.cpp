#include "check.hpp"
#include <didpix/ann/schema.hpp>

namespace didpix::ann {
namespace {
void ResolveNames(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Class> classes;
    std::vector<std::string> names;
    for (unsigned i = 0; i < n; ++i) {
        names.push_back("class_" + std::to_string(i));
        classes.push_back({i, names.back()});
    }
    Schema schema(1, std::move(classes));
    bench::measure(state, n, [&] {
        unsigned hits = 0;
        for (auto &name : names) {
            hits += schema.resolve(name) != nullptr;
        }
        return hits == n;
    });
}

BENCHMARK(ResolveNames)->Arg(64)->Arg(4096);
} // namespace
} // namespace didpix::ann
