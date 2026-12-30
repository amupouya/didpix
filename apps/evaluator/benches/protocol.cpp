#include "check.hpp"
#include <didpix/apps/evaluator/protocol.hpp>

namespace didpix::apps::evaluator {
namespace {
void CheckVocabulary(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Protocol p{{2, 1}, {}};
    for (unsigned i = 0; i < n; ++i) {
        p.classes.push_back(i * 2);
    }
    bench::measure(state, n, [&] {
        p.validate();
        return p.accepts(n * 2 - 2) && !p.accepts(n * 2 - 1);
    });
}

BENCHMARK(CheckVocabulary)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::apps::evaluator
