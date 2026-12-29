#include <didpix/model/batch.hpp>
#include <didpix/tensor/slice.hpp>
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
        if (!layout.rank() || layout.shape().front() != count || !layout.compact()) {
            throw std::invalid_argument("Batch rows do not match sample identities");
        }
        positions.push_back(i);
    }
    if (!names.empty()) {
        throw std::invalid_argument("Missing row input");
    }
    return positions;
}

// Retain shared bindings and slice the original views, never the previous chunk.
void window(std::span<const Input> inputs, std::span<const size_t> rows, size_t start,
            size_t length, std::span<Input> chunk) {
    const tensor::Range range{static_cast<ptrdiff_t>(start),
                              static_cast<ptrdiff_t>(start + length)};
    for (auto i : rows) {
        const auto &source = inputs[i].value;
        chunk[i].value = source.rebind(tensor::slice(source.layout(), 0, range));
    }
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
    std::vector<Output> outputs;
    for (const auto &name : spec.outputs) {
        outputs.push_back({name});
    }
    std::vector<Input> chunk(inputs.begin(), inputs.end());
    const auto tail = ids.size() % spec.max_rows;
    while (progress.delivered < ids.size()) {
        const auto count = std::min(spec.max_rows, ids.size() - progress.delivered);
        std::optional<Result> result;
        try {
            tensor::checkpoint(stop);
            // Reject an incompatible tail before publishing the first chunk.
            if (!progress.delivered && tail && tail != ids.size()) {
                window(inputs, rows, ids.size() - tail, tail, chunk);
                (void)prepare(session.signature(), chunk, outputs, spec.limits);
            }
            window(inputs, rows, progress.delivered, count, chunk);
            result = run(session, chunk, outputs, spec.limits, spec.phase);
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
