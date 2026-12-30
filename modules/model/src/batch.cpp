#include <didpix/model/batch.hpp>
#include <didpix/model/invocation.hpp>
#include <algorithm>
#include <unordered_set>

namespace didpix::model {
namespace {

std::vector<size_t> positions(std::span<const Input> inputs, const Batch &spec, size_t count) {
    std::unordered_set<std::string_view> names(spec.rows.begin(), spec.rows.end());
    if (names.empty() || names.size() != spec.rows.size()) {
        throw std::invalid_argument("Ambiguous row inputs");
    }
    std::vector<size_t> positions;
    for (size_t i = 0; i < inputs.size(); ++i) {
        if (!names.erase(inputs[i].name)) {
            continue;
        }
        const auto &layout = inputs[i].value.layout();
        if (!layout.rank() || layout.shape().front() != count) {
            throw std::invalid_argument("Batch rows do not match sample identities");
        }
        positions.push_back(i);
    }
    if (!names.empty()) {
        throw std::invalid_argument("Missing row input");
    }
    return positions;
}

// Keep the successful probe. A full-size window and a possible shorter
// tail are the only two shapes that can reach the execution loop.
struct Schedule {
    size_t capacity;
    RowInvocation full;
    std::optional<RowInvocation> tail;
};

Schedule schedule(Session &session, std::span<const Input> inputs, std::span<const size_t> rows,
                  const Batch &spec, size_t size) {
    std::vector<Output> outputs;
    outputs.reserve(spec.outputs.size());
    for (const auto &name : spec.outputs) {
        outputs.push_back({name});
    }
    auto plan = [&](size_t n) {
        return RowInvocation::prepare(session, inputs, rows, n, outputs, spec.limits);
    };
    auto capacity = std::min(spec.max_rows, size);
    auto full = plan(capacity);
    if (!full) {
        size_t low = 0, high = capacity;
        while (high - low > 1) {
            const auto mid = low + (high - low) / 2;
            if (auto candidate = plan(mid)) {
                low = mid;
                full.emplace(std::move(*candidate));
            } else {
                high = mid;
            }
        }
        if (!full) {
            throw std::length_error("One row exceeds CUDA I/O budget");
        }
        capacity = low;
    }
    Schedule result{capacity, std::move(*full), {}};
    if (const auto remaining = size % capacity) {
        auto tail = plan(remaining);
        if (!tail) {
            throw std::length_error("Tail exceeds CUDA I/O budget");
        }
        result.tail.emplace(std::move(*tail));
    }
    return result;
}
} // namespace

Progress batch(Session &session, std::span<const Input> inputs, std::span<const uint64_t> ids,
               const Batch &spec, const Sink &sink) {
    if (!sink || !spec.max_rows || ids.size() > PTRDIFF_MAX) {
        throw std::invalid_argument("Invalid batch limits or sink");
    }
    Progress progress{ids.size()};
    if (ids.empty()) {
        return progress;
    }
    const auto &stop = spec.limits.stop;
    const auto rows = positions(inputs, spec, ids.size());
    std::optional<Schedule> work;
    while (progress.delivered < ids.size()) {
        size_t count = 0;
        std::optional<Result> result;
        try {
            tensor::checkpoint(stop);
            if (!work) {
                work.emplace(schedule(session, inputs, rows, spec, ids.size()));
            }
            count = std::min(work->capacity, ids.size() - progress.delivered);
            auto &call = count == work->capacity ? work->full : *work->tail;
            result = call.execute(progress.delivered, spec.phase);
        } catch (const std::runtime_error &) {
            if (!stop.stop_requested()) {
                throw;
            }
            progress.cancelled = ids.size() - progress.delivered;
            break;
        }
        // The sink owns its errors, even if it also requests cancellation.
        ++progress.calls;
        sink(ids.subspan(progress.delivered, count), std::move(*result));
        progress.delivered += count;
    }
    return progress;
}
} // namespace didpix::model
