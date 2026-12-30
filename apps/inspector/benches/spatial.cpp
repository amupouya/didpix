#include "check.hpp"
#include <didpix/apps/inspector/spatial.hpp>

namespace didpix::apps::inspector {
namespace {
void InspectOneSensor(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const model::Port cloud{"points",
                            tensor::DType::f32,
                            std::vector<model::Dim>{{1, 65536, "P"}, model::Dim::fixed(3)},
                            "PF",
                            "m",
                            {"x", "y", "z"},
                            {},
                            "lidar"};
    std::vector<model::Port> outputs;
    for (unsigned i = 0; i < n; ++i) {
        outputs.push_back({"out" + std::to_string(i), tensor::DType::u8,
                           std::vector<model::Dim>{{1, 65536, "P"}}});
    }
    const model::Signature signature({cloud}, std::move(outputs));
    const Requirement requirement{Kind::points, cloud};
    bench::measure(state, 1, [&] {
        auto result = spatial(signature, {&requirement, 1}, {&cloud, 1});
        return result.issues.empty() && result.point_counts.at("points").max == 65536;
    });
}

BENCHMARK(InspectOneSensor)->Arg(1)->Arg(512)->Arg(8192);
} // namespace
} // namespace didpix::apps::inspector
