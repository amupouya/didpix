#include "check.hpp"
#include <didpix/apps/converter/batch.hpp>
#include "dataset.hpp"

namespace didpix::apps::converter {
namespace {
void ConvertCocoBatch(benchmark::State &state) {
    const auto n = static_cast<unsigned>(state.range(0));
    auto text = workload::instances(n, 1);
    Source src(io::Reader(std::as_bytes(std::span(text))), {10, 7});
    Mapping map({3, 1}, {11, 91});
    std::vector<Request> requests;
    std::vector<Plan> plans;
    for (unsigned i = 1; i <= n; ++i) {
        requests.push_back(workload::request(i));
        plans.emplace_back(detect(src, map, requests.back()));
    }
    // Staging finishes for every image before independent readback begins.
    std::vector<std::vector<std::byte>> payloads(n);
    std::vector<Sidecar> identities(n);
    Store save = [&](const Sidecar &s, auto bytes) {
        auto index = s.request.image.id - 1;
        identities.at(index) = s;
        payloads.at(index).assign(bytes.begin(), bytes.end());
    };
    Reopen open = [&](const Request &r) {
        auto index = r.image.id - 1;
        return Artifact{identities.at(index), io::Reader(payloads.at(index))};
    };
    bench::measure(state, n, [&] {
        auto r = run(plans, requests, map, save, open);
        return r.passed() && r.bytes == 18 * n && r.verified == n;
    });
}

BENCHMARK(ConvertCocoBatch)->Arg(128)->Arg(2048);
} // namespace
} // namespace didpix::apps::converter
