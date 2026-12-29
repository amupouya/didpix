#include <didpix/pipe/replay.hpp>
#include <algorithm>
#include <cmath>
#include <system_error>
#include <unordered_set>

namespace didpix::pipe {

namespace {

void check(const ReplayLimits &limits) {
    if (limits.stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}

void debit(size_t &remaining, size_t count) {
    if (count > remaining) {
        throw std::length_error("Replay evidence budget exceeded");
    }
    remaining -= count;
}

void inspect(const RunKey &key, ReplayLimits &limits) {
    check(limits);
    debit(limits.stages, key.stages.size());
    if (key.backend.empty() || !std::isfinite(key.tolerance) || key.tolerance < 0 || !key.sampler) {
        throw std::invalid_argument("Invalid execution context");
    }
    std::unordered_set<Id> ids;
    for (const auto &input : key.inputs) {
        check(limits);
        if (!ids.insert(input.port).second || input.type.kind > Kind::scalar ||
            (!input.type.axes.empty() && input.type.axes.size() != input.shape.size()) ||
            std::ranges::find(input.shape, 0) != input.shape.end()) {
            throw std::invalid_argument("Invalid replay input");
        }
    }
    ids.clear();
    for (const auto &stage : key.stages) {
        check(limits);
        if (!ids.insert(stage.stage).second) {
            throw std::invalid_argument("Repeated replay stage");
        }
        debit(limits.draws, stage.draws.size());
        std::unordered_set<Id> draws;
        for (auto draw : stage.draws) {
            if (draw.kind < DrawKind::gate || draw.kind > DrawKind::crop ||
                !draws.insert(draw.id).second) {
                throw std::invalid_argument("Invalid draw declaration");
            }
        }
    }
}

void verify(const Choice &value, ReplayLimits &limits) {
    if (const auto real = std::get_if<double>(&value); real && !std::isfinite(*real)) {
        throw std::invalid_argument("Nonfinite recorded parameter");
    }
    if (const auto indices = std::get_if<std::vector<size_t>>(&value)) {
        debit(limits.indices, indices->size());
        auto sorted = *indices;
        std::ranges::sort(sorted);
        if (std::ranges::adjacent_find(sorted) != sorted.end()) {
            throw std::invalid_argument("Duplicate subset member");
        }
    }
    if (const auto crop = std::get_if<CropChoice>(&value)) {
        if ((!crop->window && crop->fallback) ||
            (crop->window && (!crop->window->width || !crop->window->height ||
                              crop->window->x > UINT32_MAX - crop->window->width ||
                              crop->window->y > UINT32_MAX - crop->window->height))) {
            throw std::invalid_argument("Invalid recorded crop");
        }
    }
}

// A policy can change without touching the sampled variation. A changed
// resource, coordinate convention or backend requires a separate run.
bool same_inputs(const RunKey &a, const RunKey &b) {
    return a.seed == b.seed && a.subject == b.subject && a.variation == b.variation &&
           a.group == b.group && a.inputs == b.inputs && a.backend == b.backend &&
           a.tolerance == b.tolerance && a.sampler == b.sampler;
}

} // namespace

Scope scope(const RunKey &key, Id stage, Id draw) {
    return {key.recipe, key.seed, key.subject, key.variation, stage, draw, key.group};
}

void validate(const Graph &graph, const Selection &selected, const RunKey &key) {
    const auto &recipe = graph.recipe();
    if (recipe.revision != key.recipe || selected.sources.size() != key.inputs.size() ||
        selected.nodes.size() != key.stages.size()) {
        throw std::invalid_argument("Recipe or selected schedule mismatch");
    }
    for (size_t i = 0; i < key.inputs.size(); ++i) {
        const auto &source = recipe.sources.at(selected.sources[i]);
        if (source.id != key.inputs[i].port || source.type != key.inputs[i].type) {
            throw std::invalid_argument("Replay binding mismatch");
        }
    }
    for (size_t i = 0; i < key.stages.size(); ++i) {
        const auto &node = recipe.nodes.at(selected.nodes[i]);
        if (node.id != key.stages[i].stage || node.operation != key.stages[i].operation) {
            throw std::invalid_argument("Replay operation mismatch");
        }
    }
}

Recording::Recording(RunKey key, std::vector<Resolved> choices, ReplayLimits limits)
    : key_(std::move(key)), choices_(std::move(choices)) {
    inspect(key_, limits);
    if (choices_.size() != key_.stages.size()) {
        throw std::invalid_argument("Incomplete stage evidence");
    }
    for (size_t i = 0; i < choices_.size(); ++i) {
        check(limits);
        const auto &stage = key_.stages[i];
        const auto &resolved = choices_[i];
        if (stage.stage != resolved.stage || stage.draws.size() != resolved.draws.size()) {
            throw std::invalid_argument("Incomplete stage choices");
        }
        for (size_t j = 0; j < stage.draws.size(); ++j) {
            const auto &spec = stage.draws[j];
            const auto &draw = resolved.draws[j];
            if (draw.scope != scope(key_, stage.stage, spec.id) ||
                draw.value.index() != static_cast<size_t>(spec.kind)) {
                throw std::invalid_argument("Recorded scope or parameter type mismatch");
            }
            verify(draw.value, limits);
        }
    }
}

Reuse Recording::match(const RunKey &request, ReplayMode mode, ReplayLimits limits) const {
    check(limits);
    if (mode < ReplayMode::exact || mode > ReplayMode::fork) {
        throw std::invalid_argument("Unknown replay mode");
    }
    const bool compatible = same_inputs(key_, request);
    Reuse result{{}, mode == ReplayMode::fork};
    if (mode != ReplayMode::fork) {
        // The sealed sequence already proves uniqueness and type validity.
        // Comparing in order also avoids rebuilding a stage index per frame.
        debit(limits.stages, request.stages.size());
        if (!compatible || key_.recipe != request.recipe ||
            key_.stages.size() != request.stages.size() ||
            (mode == ReplayMode::exact && key_.policy != request.policy)) {
            throw std::invalid_argument("Incompatible replay request");
        }
        result.indices.reserve(request.stages.size());
        for (size_t i = 0; i < request.stages.size(); ++i) {
            check(limits);
            debit(limits.draws, request.stages[i].draws.size());
            if (key_.stages[i] != request.stages[i]) {
                throw std::invalid_argument("Incompatible stage parameters");
            }
            result.indices.emplace_back(i);
        }
        return result;
    }

    inspect(request, limits);
    result.indices.resize(request.stages.size());
    if (!compatible) {
        return result;
    }
    std::unordered_map<Id, size_t> stages;
    for (size_t i = 0; i < key_.stages.size(); ++i) {
        stages.emplace(key_.stages[i].stage, i);
    }
    for (size_t i = 0; i < request.stages.size(); ++i) {
        check(limits);
        const auto &stage = request.stages[i];
        auto found = stages.find(stage.stage);
        if (found != stages.end() && stage == key_.stages[found->second]) {
            result.indices[i] = found->second;
        }
    }
    return result;
}

} // namespace didpix::pipe
