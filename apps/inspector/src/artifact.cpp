#include <didpix/apps/inspector/artifact.hpp>

namespace didpix::apps::inspector {

Artifact::Artifact(io::Reader input, model::GraphLimits limits)
    : snapshot_(std::move(input), limits.bytes, limits.stop), graph_(snapshot_, limits) {}

} // namespace didpix::apps::inspector
