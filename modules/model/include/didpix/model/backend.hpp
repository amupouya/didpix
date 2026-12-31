#pragma once
/// @file
/// @brief Runtime-independent compilation and synchronous tensor execution.
#include <didpix/model/compat.hpp>
#include <didpix/tensor/view.hpp>
#include <memory>

namespace didpix::tensor {
class CudaBuffer;
}

namespace didpix::model {

/// The arena excludes the CUDA context, library workspaces and caller buffers.
/// io_bytes limits the combined logical input and output bytes per invocation.
struct CudaOptions {
    int device = 0;
    std::size_t arena_bytes = 1u << 30;
    std::size_t io_bytes = 1u << 28;
    /// Explicitly permit ONNX Runtime to partition the graph. Recorded as cuda:N+cpu.
    bool allow_cpu = false;
};

/// Borrow an already allocated GPU tensor for one synchronous call.
struct DevicePort {
    std::size_t index;
    const tensor::CudaBuffer &value;
};

struct Options {
    unsigned threads = 1;
    bool optimize = true;
};

/// The index refers to the declared signature, independent of request order.
struct Destination {
    std::size_t index;
    tensor::Writable value;
};

/// Adapter boundary. Inputs are in declaration order. The caller validates
/// compact, disjoint storage and concrete shapes before invoking the kernel.
/// Borrows expire on return. Discard all destinations on an exception.
class Kernel {
public:
    virtual ~Kernel() = default;
    virtual void execute(std::span<const tensor::View> inputs, std::span<const Destination> outputs,
                         std::stop_token stop) = 0;
    virtual void execute_device(std::span<const DevicePort> inputs,
                                std::span<const DevicePort> outputs, std::stop_token stop);

    [[nodiscard]] virtual std::optional<CudaOptions> cuda() const noexcept { return {}; }
};

/// A compiler must own any state needed after returning. No artifact or
/// sidecar borrow survives compilation. One kernel belongs to one worker.
using Compiler =
    std::function<std::unique_ptr<Kernel>(const Graph &, const Artifact &, const Files &, Options)>;

class Backend {
public:
    Backend(Profile profile, Compiler compiler);

    [[nodiscard]] const Profile &profile() const & noexcept { return profile_; }

    const Profile &profile() const && = delete;
    /// Compare the inspected digest and all adapter requirements before compilation.
    [[nodiscard]] std::unique_ptr<Kernel> compile(const Graph &graph, const Artifact &artifact,
                                                  const Properties &roles, const Files &files = {},
                                                  Options options = {},
                                                  std::stop_token stop = {}) const;

private:
    Profile profile_;
    Compiler compiler_;
};

/// Empty in builds configured with DIDPIX_WITH_ORT=OFF.
[[nodiscard]] std::optional<Backend> onnx_cpu();

/// Empty in CPU-only builds. A requested GPU must exist. Unsupported graphs
/// fail compilation unless the caller explicitly enables CPU partitioning.
[[nodiscard]] std::optional<Backend> onnx_cuda(CudaOptions options = {});
} // namespace didpix::model
