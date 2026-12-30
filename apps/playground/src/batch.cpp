#include <didpix/apps/playground/batch.hpp>

namespace didpix::apps::playground {

Totals batch(const Recipe &recipe, std::span<const Original> sources, const Receive &receive,
             data::Limits limits) {
    limits.check(sources.size());
    limits.emit(sources.size());
    if (!receive) {
        throw std::invalid_argument("Missing batch callback");
    }

    Totals totals;
    std::optional<Plan> plan;
    for (size_t i = 0; i < sources.size(); ++i) {
        limits.check();
        auto &source = sources[i];
        std::optional<Result> result;
        std::exception_ptr failure;
        try {
            auto spec = describe(source.image);
            if (!plan || plan->source() != spec) {
                plan.emplace(recipe, spec, limits.bytes);
            }
            result.emplace(run(*plan, source, {}, limits.stop));
        } catch (const std::bad_alloc &) {
            throw;
        } catch (const std::exception &) {
            limits.check();
            failure = std::current_exception();
        }
        // Keep the host callback outside the transform exception boundary.
        receive({i, source.ref, result ? &*result : nullptr, failure});
        if (failure) {
            ++totals.failed;
        } else {
            ++totals.completed;
        }
    }
    return totals;
}

} // namespace didpix::apps::playground
