#pragma once

/// @file
/// @brief Synchronous execution of prepared pipelines with owned outputs and optional tracing.

#include <didpix/pipe/image.hpp>
#include <didpix/pipe/labels.hpp>
#include <didpix/pipe/plan.hpp>
#include <didpix/pipe/replay.hpp>
#include <didpix/pipe/spatial.hpp>
#include <didpix/pipe/trace.hpp>
#include <atomic>
#include <functional>
#include <memory>

namespace didpix::pipe {

struct Feed {
    Id port;
    Origin origin;
    Layout layout;
    std::span<const std::byte> bytes;
    std::optional<Id> calibration = {};
};

struct Read {
    Id port;
    const Layout &layout;
    std::span<const std::byte> bytes;
};

struct Write {
    Id port;
    Layout layout;
    std::span<std::byte> bytes;
    std::optional<Placement> placement = {};
    std::vector<ChangeRecord> changes = {};
};

/// Inputs follow edge order. Outputs follow port order. A kernel must fill
/// every output, specifying concrete extents for dynamic results. All views
/// expire on return and may not be rebound to external storage.
struct Call {
    std::span<const Read> inputs;
    std::span<Write> outputs;
    std::span<std::byte> scratch;
    const Resolved &choices;
    std::stop_token stop;
};

using Kernel = std::function<void(Call)>;

struct Adapter {
    Id node;
    Operation operation;
    Id settings;
    Kernel kernel;
};

struct Product {
    Id id;
    Layout layout;
    std::shared_ptr<const std::vector<std::byte>> storage;
    std::optional<Placement> placement;

    /// Only the logical prefix of a reusable block belongs to the result.
    [[nodiscard]] std::span<const std::byte> bytes() const &;
    std::span<const std::byte> bytes() const && = delete;
};

enum class Status { pending, produced, skipped, failed, cancelled };

struct Report {
    Id stage;
    Status status;
};

struct Result {
    std::vector<Product> outputs;
    std::vector<Report> stages;
    Trace trace;
};

/// The nested exception carries the provider error. No partial product escapes.
struct RunError : std::runtime_error {
    std::vector<Report> stages;
    explicit RunError(std::vector<Report> stages);
};

/// The workflow supplies distributions and bypass policy, never a worker seed.
using DrawValue = std::function<Choice(const StageKey &, DrawSpec, Sampler &)>;
using SkipStage = std::function<bool(const StageKey &, std::span<const Draw>)>;

/// Reuse temporary blocks across synchronous calls. Never retains feed
/// pointers, replay state or delivered storage. One active call per workspace.
class Workspace {
    friend class Runner;
    std::atomic_flag active_{};
    std::vector<std::byte> scratch_;
    std::vector<std::shared_ptr<std::vector<std::byte>>> storage_;
};

class Runner {
public:
    /// Bind each active stage once. Kernels shared between workers must be reentrant.
    Runner(Plan plan, std::vector<Adapter> adapters);

    [[nodiscard]] const Plan &plan() const & noexcept { return plan_; }

    const Plan &plan() const && = delete;

    /// Sample a fresh execution once. A replay requires only the sealed result.
    [[nodiscard]] Recording resolve(RunKey key, const DrawValue &draw, const SkipStage &skip = {},
                                    ReplayLimits limits = {}) const;

    /// Feed order follows the selected sources. Execution consumes concrete
    /// choices only. Seal any fork with changed choices before running it.
    [[nodiscard]] Result run(std::span<const Feed> inputs, const RunKey &request,
                             const Recording &record, ReplayMode mode = ReplayMode::exact,
                             TraceLimits trace = {.mode = TraceMode::off},
                             std::stop_token stop = {}) const;

    /// Borrow worker-local storage. Retained products are independent of it.
    [[nodiscard]] Result run_with(Workspace &workspace, std::span<const Feed> inputs,
                                  const RunKey &request, const Recording &record,
                                  ReplayMode mode = ReplayMode::exact,
                                  TraceLimits trace = {.mode = TraceMode::off},
                                  std::stop_token stop = {}) const;

private:
    Plan plan_;

    struct Bound {
        Adapter adapter;
        std::vector<std::size_t> bypass;
    };

    std::vector<Bound> stages_;
};

/// Bind a fixed warp or read a concrete crop from a recorded draw index.
[[nodiscard]] Kernel image_kernel(img::Format format, tensor::DType dtype, Warp warp,
                                  Sampling sampling = {}, Plane plane = Plane::color,
                                  std::optional<std::size_t> crop_draw = {});

/// Bind an image effect, including explicit source and target color formats.
[[nodiscard]] Kernel effect_kernel(img::Format source, img::Format target, tensor::DType dtype,
                                   Effect effect);

/// Bind fused channel packing or a numeric tensor conversion.
[[nodiscard]] Kernel pack_kernel(img::Format format, tensor::DType dtype, Packing packing);
[[nodiscard]] Kernel convert_kernel(tensor::DType source, tensor::DType target,
                                    Conversion conversion);

/// Bind packed XYZ float64 rows. The output has exactly the input dimensions.
[[nodiscard]] Kernel point_kernel(Spatial motion);

struct Augmented {
    std::vector<Derived> labels;
    std::vector<Verdict> decisions;
};

/// Use the actual placement of one image stage for all linked annotations.
/// Reevaluate the returned labels directly if only the policy changes.
[[nodiscard]] Augmented annotate(const Product &product, std::span<const Label> input,
                                 ann::SchemaVersion schema, const ann::Policy &policy,
                                 const ann::Skeleton *mirror = nullptr, LabelLimits limits = {});

} // namespace didpix::pipe
