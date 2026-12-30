#include "check.hpp"
#include <didpix/apps/probe/infer.hpp>
#include <didpix/apps/probe/target.hpp>

namespace didpix::apps::probe {
namespace {
void RecoverPreprocessing(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    auto input = target(Pattern::mixed, 2 * n, n);
    img::View src(input.read(), img::Format::rgb);
    auto resized = render(src, {n, n}, Mode::letterbox);
    img::View frame(resized.read(), img::Format::rgb);
    tensor::Tensor packed(tensor::DType::f32, {1, 3, n, n}, n * n * 12);
    img::Channel order[]{{2, .01f, -1}, {1, .02f, 3}, {0, .1f, 0}};
    img::prepare({&frame, 1}, packed.write(), img::Axes::chw, order);
    bench::measure(state, n * n, [&] {
        auto r = infer(src, {packed.read(), Site::input});
        auto u = r.unique();
        return u && u->geometry.mode == Mode::letterbox && u->transform.order[0] == 2 &&
               u->layout.axes == Axes::nchw;
    });
}

BENCHMARK(RecoverPreprocessing)->Arg(224)->Arg(640);
} // namespace
} // namespace didpix::apps::probe
