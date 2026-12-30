#include "check.hpp"
#include <didpix/apps/augmentor/policy.hpp>

namespace didpix::apps::augmentor {
namespace {
void ReassessVisibility(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    std::array<std::byte, 12000> bytes{};
    Original o{{{1, 5}, 3},
               img::View({bytes, img::DType::u8, tensor::Layout({120, 100})}, img::Format::gray)};
    Recipe recipe({1, 7}, {{13, {{Crop{30, 120, pipe::Window{0, 0, 30, 120}}}}}});
    Sample sample(recipe, o.source(), {42});
    Workspace w;
    auto image = w.render(Replay(sample, o.source()), o);
    // Labels borrow their attachments for the entire run.
    std::vector<ann::Attachment> shapes;
    shapes.reserve(n);
    std::vector<pipe::Label> input;
    input.reserve(n);
    for (unsigned i = 1; i <= n; ++i) {
        double x = i % 2 ? 10. : 28.;
        shapes.push_back({i, {i, 3}, 4, {5}, geo::XYXY{x, 0, x + 10, 10}});
        input.push_back({{5, 3}, shapes.back(), 2});
    }
    auto e = labels(image, input);
    ann::Schema schema(1, {{2, "car"}});
    ann::Policy policy(1, schema, {{2, ann::Action::drop, .5}});
    bench::measure(state, n, [&] {
        auto r = assess(e, 1, policy);
        return r.rows.size() == n && !r.rows.front().dropped() && r.rows.back().dropped();
    });
}

BENCHMARK(ReassessVisibility)->Arg(1024)->Arg(16384);
} // namespace
} // namespace didpix::apps::augmentor
