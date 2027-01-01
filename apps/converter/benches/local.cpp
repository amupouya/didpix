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

// Include the durable writes, file close and independent verification.
// Delete only this run's staging directory outside the measured interval.
template <bool shared>
void DurableSelection(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    auto text = workload::instances(n, 8);
    Source source(io::Reader(std::as_bytes(std::span(text))), {10, 7});
    Mapping mapping({3, 1}, {11, 91});
    std::vector<Request> requests;
    std::vector<Plan> plans;
    detect_all(
        source, mapping, [](const auto &image) { return workload::request(image.id); },
        [&](Detection d) {
            requests.push_back(d.identity().request);
            plans.emplace_back(std::move(d));
        });
    namespace fs = std::filesystem;
    const auto root =
        fs::temp_directory_path() / ("didpix-stage-" + std::to_string(std::random_device{}()));
    if (!fs::create_directory(root)) {
        state.SkipWithError("Cannot create isolated staging parent");
        return;
    }
    const auto stage = root / "batch";
    constexpr auto deliver = shared ? run_manifest : run_local;
    for (auto _ : state) {
        const auto result = deliver(plans, requests, mapping, stage, {.tolerance = 1e-8});
        if (!result.passed() || result.verified != n) {
            state.SkipWithError("Incomplete durable selection");
            break;
        }
        state.PauseTiming();
        fs::remove_all(stage);
        state.ResumeTiming();
    }
    fs::remove_all(root);
    state.SetLabel(DIDPIX_BENCH_SOURCE);
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK_TEMPLATE(DurableSelection, false)->Arg(2048)->UseRealTime()->Iterations(1);
BENCHMARK_TEMPLATE(DurableSelection, true)->Arg(2048)->UseRealTime()->Iterations(1);
BENCHMARK(LocalReadback)->Args({128, 1})->Args({2048, 1})->Args({8, 16384})->UseRealTime();
} // namespace
} // namespace didpix::apps::converter
