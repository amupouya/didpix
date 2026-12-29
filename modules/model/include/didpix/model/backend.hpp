#pragma once
/// @file
/// @brief Runtime-independent compilation and synchronous CPU execution.
#include <didpix/model/compat.hpp>
#include <didpix/tensor/view.hpp>
#include <memory>

namespace didpix::model {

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
} // namespace didpix::model
