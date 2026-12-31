#include <didpix/model/backend.hpp>
#ifdef DIDPIX_WITH_ORT
#include "backend_ort.hpp"
#include <array>
#include <filesystem>
#include <utility>
#endif

namespace didpix::model {
#ifdef DIDPIX_WITH_ORT
namespace ort {
namespace {
Ort::SessionOptions configure(const Graph &graph, const Files &files, Options options,
                              const std::optional<CudaOptions> &gpu) {
    Ort::SessionOptions config;
    config.SetIntraOpNumThreads(static_cast<int>(options.threads));
    config.SetInterOpNumThreads(1);
    config.SetExecutionMode(ExecutionMode::ORT_SEQUENTIAL);
    config.AddConfigEntry("session.intra_op.allow_spinning", "0");
    config.SetGraphOptimizationLevel(options.optimize ? ORT_ENABLE_ALL : ORT_DISABLE_ALL);
#ifdef DIDPIX_WITH_CUDA
    if (gpu) {
        enable(config, *gpu);
    }
#else
    (void)gpu;
#endif
    if (graph.info().manifest.empty()) {
        return config;
    }

    // Supply only explicitly declared, verified resources. Never open a path
    // relative to the process working directory.
    std::set<std::string> seen;
    std::vector<std::basic_string<ORTCHAR_T>> names;
    std::vector<char *> buffers;
    std::vector<size_t> lengths;
    for (const auto &ref : graph.info().manifest) {
        if (!seen.insert(ref.location).second) {
            continue;
        }
        auto data = files.at(ref.location).bytes();
        names.push_back(std::filesystem::path(ref.location).native());
        buffers.push_back(reinterpret_cast<char *>(const_cast<std::byte *>(data.data())));
        lengths.push_back(data.size());
    }
    config.AddExternalInitializersFromFilesInMemory(names, buffers, lengths);
    return config;
}

} // namespace

Ort::Value wrap(const Ort::MemoryInfo &memory, const Port &port, tensor::DType type,
                const tensor::Shape &shape, void *data, size_t bytes) {
    if (port.dtype != type) {
        throw std::invalid_argument("Runtime element type mismatch");
    }
    std::array<int64_t, tensor::max_rank> dims;

    for (size_t i = 0; i < shape.size(); ++i) {
        if (!std::in_range<int64_t>(shape[i])) {
            throw std::length_error("Runtime dimension overflow");
        }
        dims[i] = static_cast<int64_t>(shape[i]);
    }
    if (reinterpret_cast<uintptr_t>(data) % tensor::width(type)) {
        throw std::invalid_argument("Unaligned model buffer");
    }
    return Ort::Value::CreateTensor(memory, data, bytes, dims.data(), shape.size(),
                                    static_cast<ONNXTensorElementDataType>(port.native_type));
}

namespace {
void submit(std::stop_token stop, auto &&invoke) {
    tensor::checkpoint(stop);
    Ort::RunOptions run;
    std::stop_callback cancel(stop, [&]() noexcept {
        auto &api = Ort::GetApi();
        if (auto error = api.RunOptionsSetTerminate(run)) {
            api.ReleaseStatus(error);
        }
    });
    try {
        invoke(run);
    } catch (const Ort::Exception &e) {
        tensor::checkpoint(stop);
        throw std::runtime_error(e.what());
    }
    tensor::checkpoint(stop);
}

class Worker final : public Kernel {
public:
    Worker(const Graph &graph, const Artifact &model, const Files &files, Options options,
           std::optional<CudaOptions> gpu)
        : signature_(graph.info().signature), gpu_(gpu),
          session_(environment_, model.bytes().data(), model.bytes().size(),
                   configure(graph, files, options, gpu)) {
        if (session_.GetInputCount() != signature_.inputs().size() ||
            session_.GetOutputCount() != signature_.outputs().size()) {
            throw std::invalid_argument("Runtime signature mismatch");
        }
        for (const auto &p : signature_.inputs()) {
            names_.push_back(p.name.c_str());
        }
    }

    void execute(std::span<const tensor::View> inputs, std::span<const Destination> outputs,
                 std::stop_token stop) override {
        tensor::checkpoint(stop);
        if (inputs.size() != names_.size() || outputs.empty()) {
            throw std::invalid_argument("Missing model bindings");
        }
        size_t remaining = gpu_ ? gpu_->io_bytes : SIZE_MAX;
        auto host = [&](const Port &port, const auto &view) {
            const auto bytes = view.flat();
            if (bytes.size() > remaining) {
                throw std::length_error("Model I/O budget exceeded");
            }
            remaining -= bytes.size();
            // ORT uses the same constructor for input and output memory.
            return wrap(cpu_, port, view.dtype(), view.layout().shape(),
                        const_cast<std::byte *>(bytes.data()), bytes.size());
        };
        std::vector<Ort::Value> reads, writes;
        std::vector<const char *> names;
        reads.reserve(inputs.size());
        writes.reserve(outputs.size());
        names.reserve(outputs.size());
        for (size_t i = 0; i < inputs.size(); ++i) {
            reads.push_back(host(signature_.inputs()[i], inputs[i]));
        }
        for (const auto &out : outputs) {
            if (out.index >= signature_.outputs().size()) {
                throw std::out_of_range("Unknown model output");
            }
            const auto &port = signature_.outputs()[out.index];
            names.push_back(port.name.c_str());
            writes.push_back(host(port, out.value));
        }
        submit(stop, [&](Ort::RunOptions &run) {
            session_.Run(run, names_.data(), reads.data(), reads.size(), names.data(),
                         writes.data(), writes.size());
        });
    }

    std::optional<CudaOptions> cuda() const noexcept override { return gpu_; }

#ifdef DIDPIX_WITH_CUDA
    void execute_device(std::span<const DevicePort> inputs, std::span<const DevicePort> outputs,
                        std::stop_token stop) override {
        if (!gpu_ || inputs.size() != names_.size() || outputs.empty()) {
            throw std::invalid_argument("Missing CUDA worker or bindings");
        }
        submit(stop, [&](Ort::RunOptions &run) {
            Ort::IoBinding binding(session_);
            ort::bind(binding, signature_, *gpu_, inputs, outputs);
            binding.SynchronizeInputs();
            session_.Run(run, binding);
            binding.SynchronizeOutputs();
        });
    }
#endif

private:
    Signature signature_;
    std::optional<CudaOptions> gpu_;
    Ort::MemoryInfo cpu_ = Ort::MemoryInfo::CreateCpu(OrtArenaAllocator, OrtMemTypeDefault);
    // ORT shares the underlying environment. Release this reference after
    // the session, while the provider and CUDA runtime are still loaded.
    Ort::Env environment_{ORT_LOGGING_LEVEL_ERROR, "didpix"};
    Ort::Session session_;
    std::vector<const char *> names_;
};
} // namespace

Backend backend(std::optional<CudaOptions> gpu) {
    using D = tensor::DType;
    // Conservative preflight profile. ORT performs operator-specific validation.
    Profile profile{"ONNX Runtime",
                    Ort::GetVersionString(),
                    gpu ? "cuda:" + std::to_string(gpu->device) + (gpu->allow_cpu ? "+cpu" : "")
                        : "cpu",
                    10,
                    {{"", 22}, {"ai.onnx.ml", 5}},
                    {D::boolean, D::u8, D::i8, D::u16, D::i16, D::u32, D::i32, D::u64, D::i64,
                     D::f16, D::bf16, D::f32, D::f64}};
    return Backend(std::move(profile), [gpu](const Graph &graph, const Artifact &artifact,
                                             const Files &files, Options options) {
        try {
            return std::make_unique<Worker>(graph, artifact, files, options, gpu);
        } catch (const Ort::Exception &e) {
            throw std::runtime_error(e.what());
        }
    });
}
} // namespace ort
#endif

std::optional<Backend> onnx_cpu() {
#ifdef DIDPIX_WITH_ORT
    return ort::backend({});
#else
    return {};
#endif
}
} // namespace didpix::model
