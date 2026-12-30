#include "check.hpp"
#include <didpix/ann/attr.hpp>

namespace didpix::ann {
namespace {
void FindAttributeFields(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::vector<Field> source;
    for (unsigned i = 0; i < n; ++i) {
        source.push_back({i, "flag" + std::to_string(i), FieldType::boolean});
    }
    Attributes fields(source);
    bench::measure(state, n, [&] {
        for (unsigned i = 0; i < n; ++i) {
            auto f = fields.find(n - i - 1);
            if (!f || f->id != n - i - 1) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(FindAttributeFields)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::ann
