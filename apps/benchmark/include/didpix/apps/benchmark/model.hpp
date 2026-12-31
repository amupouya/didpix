#pragma once
/// @file Bind already prepared storage. The caller retains the session and buffers.
#include <didpix/apps/benchmark/run.hpp>
#include <didpix/model/run.hpp>

namespace didpix::model {
struct Resident;
}

namespace didpix::apps::benchmark {
/// Stamp the actual backend, version, sidecar digests and execution settings.
[[nodiscard]] Spec identify(Spec spec, const model::Session &session);

struct Feed {
    std::span<const model::Input> inputs;
    std::span<const model::Output> outputs;
    /// Leading batch axis of this input. Other inputs may be shared or scalar.
    /// Use nullopt for a single unbatched example, such as a whole point cloud.
    std::optional<size_t> batched = 0;
};

/// One synchronous dispatch, including runtime-managed transfers. No padding or casting.
[[nodiscard]] model::Result dispatch(model::Session &, Call, Feed, model::Limits limits = {});
/// Requires a CUDA build and caller-owned resident buffers. Never falls back to host storage.
void resident(model::Session &, Call, std::span<const model::Resident> inputs,
              std::span<const model::Resident> outputs, model::Limits limits = {},
              size_t batched = 0);
} // namespace didpix::apps::benchmark
