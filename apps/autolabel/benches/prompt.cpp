#include "check.hpp"
#include "../tests/fixture.hpp"
#include <didpix/apps/autolabel/prompt.hpp>

namespace didpix::apps::autolabel {
namespace {
void ReusePromptFeatures(benchmark::State &state) {
    auto s = test::spec(Task::refine);
    s.prompts.clicks = true;
    auto profile = std::make_shared<const Profile>(s, *test::schema());
    FeatureKey k{test::ticket().pin.source, {{3, 2}, "encoder", "prep"}, "full"};
    auto feature = std::make_shared<const tensor::Tensor>(tensor::DType::f32,
                                                          tensor::Shape{256, 256, 64}, 1u << 24);
    bench::measure(state, 100, [&] {
        Features f(1u << 24);
        Prompts p(k.source, profile, {512, 512});
        int calls = 0;
        for (int i = 0; i < 100; ++i) {
            p.add(predict::Click{{double(i), 1}, i % 2 == 0});
            auto lease = f.acquire(k, [&](auto &e) {
                ++calls;
                e.replace(k.encoder, feature);
            });
            if (lease->lookup(k.encoder) != feature) {
                return false;
            }
        }
        return calls == 1 && p.current().clicks.size() == 100;
    });
}

BENCHMARK(ReusePromptFeatures);
} // namespace
} // namespace didpix::apps::autolabel
