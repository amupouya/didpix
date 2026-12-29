#include <didpix/model/backend.hpp>
#include <climits>

namespace didpix::model {

void Kernel::execute_device(std::span<const DevicePort>, std::span<const DevicePort>,
                            std::stop_token) {
    throw std::logic_error("Worker does not accept CUDA bindings");
}

#ifndef DIDPIX_WITH_CUDA
std::optional<Backend> onnx_cuda(CudaOptions) {
    return {};
}
#endif

Backend::Backend(Profile profile, Compiler compiler)
    : profile_(std::move(profile)), compiler_(std::move(compiler)) {
    if (!compiler_) {
        throw std::invalid_argument("Missing model compiler");
    }
}

std::unique_ptr<Kernel> Backend::compile(const Graph &graph, const Artifact &artifact,
                                         const Properties &roles, const Files &files,
                                         Options options, std::stop_token stop) const {
    tensor::checkpoint(stop);
    if (!options.threads || options.threads > INT_MAX || graph.digest() != artifact.digest()) {
        throw std::invalid_argument("Invalid worker count or stale model bytes");
    }
    const auto issues = compatibility(graph, profile_, roles, files, stop);
    if (!issues.empty()) {
        throw std::invalid_argument("Incompatible model: " + issues.front().subject);
    }
    auto kernel = compiler_(graph, artifact, files, options);
    tensor::checkpoint(stop);
    if (!kernel) {
        throw std::runtime_error("Compiler returned no kernel");
    }
    return kernel;
}
} // namespace didpix::model
