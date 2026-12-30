#include "check.hpp"
#include <didpix/model/signature.hpp>

namespace didpix::model {
namespace {
void BindPortShapes(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    Port input{"xyz", tensor::DType::f32, std::vector<Dim>{{0, n, "P"}, Dim::fixed(3)}};
    Port output{"scores", tensor::DType::f32, std::vector<Dim>{{0, n, "P"}}};
    bench::measure(state, n, [&] {
        for (unsigned i = 1; i <= n; ++i) {
            Symbols symbols;
            match(input, tensor::DType::f32, {i, 3}, symbols);
            if (resolve(output, symbols) != tensor::Shape{i}) {
                return false;
            }
        }
        return true;
    });
}

BENCHMARK(BindPortShapes)->Arg(64)->Arg(4096)->Arg(65536);
} // namespace
} // namespace didpix::model
