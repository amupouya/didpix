#include "check.hpp"
#include "dataset.hpp"
#include <didpix/apps/converter/local.hpp>
#include <random>

namespace didpix::apps::converter {
namespace {
void LocalReadback(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    const auto rows = static_cast<unsigned>(state.range(1));
    auto text = workload::instances(n, rows);
    Source source(io::Reader(std::as_bytes(std::span(text))), {10, 7});
    Mapping mapping({3, 1}, {11, 91});
    std::vector<Request> requests;
    std::vector<Plan> plans;
    for (unsigned i = 1; i <= n; ++i) {
        requests.push_back(workload::request(i));
        plans.emplace_back(detect(source, mapping, requests.back()));
    }
    namespace fs = std::filesystem;
    auto root =
        fs::temp_directory_path() / ("didpix-local-" + std::to_string(std::random_device{}()));
    if (!fs::create_directory(root)) {
        state.SkipWithError("Cannot create isolated staging parent");
        return;
    }
    auto stage = root / "batch";
    auto result = run_local(plans, requests, mapping, stage);
    if (!result.passed()) {
        state.SkipWithError("Failed initial staging");
    } else {
        bench::measure(state, n, [&] {
            for (const auto &plan : plans) {
                if (!verify_local(stage, plan, mapping).passed()) {
                    return false;
                }
            }
            return true;
        });
    }
    fs::remove_all(root);
}

BENCHMARK(LocalReadback)->Args({128, 1})->Args({2048, 1})->Args({8, 16384})->UseRealTime();
} // namespace
} // namespace didpix::apps::converter
