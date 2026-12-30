#include "check.hpp"
#include <didpix/apps/inspector/ports.hpp>

namespace didpix::apps::inspector {
namespace {
void ResolvePorts(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    using D = model::Dim;
    model::Signature s({{"cloud", tensor::DType::f32, std::vector<D>{{1, n, "P"}, D::fixed(3)}}},
                       {{"label", tensor::DType::u8, std::vector<D>{{1, n, "P"}}}});
    bench::measure(state, n, [&] {
        for (unsigned i = 1; i <= n; ++i) {
            auto result = ports(s, {{"P", i}});
            if (result.inputs[0].bytes != 12 * i || result.outputs[0].bytes != i) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(ResolvePorts)->Arg(8)->Arg(128)->Arg(65536);
} // namespace
} // namespace didpix::apps::inspector
