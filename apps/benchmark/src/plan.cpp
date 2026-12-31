#include <didpix/apps/benchmark/plan.hpp>
#include <stdexcept>

namespace didpix::apps::benchmark {
Plan plan(Workload workload, std::span<const Spec> cases, Protocol p, const Support &support) {
    if (cases.empty() || !p.blocks || !p.max_workers || !p.max_samples ||
        cases.size() > p.max_samples / p.blocks || p.warmups > p.max_samples) {
        throw std::invalid_argument("Invalid or unbounded experiment");
    }
    Plan result{std::move(workload), p, {}, {}};
    // Equal batch widths share immutable shape buckets and row windows.
    std::map<uint32_t, std::shared_ptr<const Layout>> layouts;
    size_t remaining = p.max_samples;
    for (const auto &spec : cases) {
        validate(spec);
        auto &layout = layouts[spec.batch];
        if (!layout) {
            layout = std::make_shared<const Layout>(partition(result.workload, spec.batch));
        }
        auto reason = spec.workers > p.max_workers ? std::string("Worker limit") : std::string{};
        if (reason.empty() && support) {
            reason = support(spec, *layout);
        }
        if (reason.empty() && layout->batches.size() > remaining / p.blocks) {
            reason = "Exact timing capacity exceeded";
        }
        if (reason.empty()) {
            remaining -= layout->batches.size() * p.blocks;
        }
        result.cases.push_back({spec, std::move(reason), layout});
    }
    for (uint32_t block = 0; block < p.blocks; ++block) {
        const bool reversed = (p.seed ^ block) & 1;
        for (size_t i = 0; i < cases.size(); ++i) {
            auto index = reversed ? cases.size() - 1 - i : i;
            if (result.cases[index].excluded.empty()) {
                result.order.push_back({index, block});
            }
        }
    }
    return result;
}
} // namespace didpix::apps::benchmark
