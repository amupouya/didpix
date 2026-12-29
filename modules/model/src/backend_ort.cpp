#include <didpix/model/backend.hpp>
#ifdef DIDPIX_WITH_ORT
#include <onnxruntime_cxx_api.h>
#include <array>
#include <filesystem>
#include <utility>
#endif

namespace didpix::model {
#ifdef DIDPIX_WITH_ORT
namespace {
Ort::Env &environment() {
    static Ort::Env env(ORT_LOGGING_LEVEL_ERROR, "didpix");
    return env;
}

Ort::SessionOptions configure(const Graph &graph, const Files &files, Options options) {
    Ort::SessionOptions config;
    config.SetIntraOpNumThreads(static_cast<int>(options.threads));
    config.SetInterOpNumThreads(1);
    config.SetExecutionMode(ExecutionMode::ORT_SEQUENTIAL);
    config.AddConfigEntry("session.intra_op.allow_spinning", "0");
    config.SetGraphOptimizationLevel(options.optimize ? ORT_ENABLE_ALL : ORT_DISABLE_ALL);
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

Ort::Value wrap(const Ort::MemoryInfo &cpu, const Port &port, const auto &view) {
    if (port.dtype != view.dtype()) {
        throw std::invalid_argument("Runtime element type mismatch");
    }
    std::array<int64_t, tensor::max_rank> dims;
    const auto &shape = view.layout().shape();
    for (size_t i = 0; i < shape.size(); ++i) {
        if (!std::in_range<int64_t>(shape[i])) {
            throw std::length_error("Runtime dimension overflow");
        }
        dims[i] = static_cast<int64_t>(shape[i]);
    }
    const auto bytes = view.flat();
    // ORT uses one constructor for both input and output buffers. Input
    // OrtValues are passed to Run through its const input array.
    auto data = const_cast<std::byte *>(bytes.data());
    if (reinterpret_cast<uintptr_t>(data) % tensor::width(view.dtype())) {
        throw std::invalid_argument("Unaligned model buffer");
    }
    return Ort::Value::CreateTensor(cpu, data, bytes.size(), dims.data(), shape.size(),
                                    static_cast<ONNXTensorElementDataType>(port.native_type));
}

class Cpu final : public Kernel {
public:
    Cpu(const Graph &graph, const Artifact &model, const Files &files, Options options)
        : signature_(graph.info().signature),
          session_(environment(), model.bytes().data(), model.bytes().size(),
                   configure(graph, files, options)) {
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
        std::vector<Ort::Value> reads, writes;
        std::vector<const char *> names;
        reads.reserve(inputs.size());
        writes.reserve(outputs.size());
        names.reserve(outputs.size());
        for (size_t i = 0; i < inputs.size(); ++i) {
            reads.push_back(wrap(cpu_, signature_.inputs()[i], inputs[i]));
        }
        for (const auto &out : outputs) {
            if (out.index >= signature_.outputs().size()) {
                throw std::out_of_range("Unknown model output");
            }
            const auto &port = signature_.outputs()[out.index];
            names.push_back(port.name.c_str());
            writes.push_back(wrap(cpu_, port, out.value));
        }
        Ort::RunOptions run;
        std::stop_callback cancel(stop, [&]() noexcept {
            // Cancellation callbacks cannot throw across a stop request.
            auto &api = Ort::GetApi();
            if (auto error = api.RunOptionsSetTerminate(run)) {
                api.ReleaseStatus(error);
            }
        });
        try {
            session_.Run(run, names_.data(), reads.data(), reads.size(), names.data(),
                         writes.data(), writes.size());
        } catch (const Ort::Exception &e) {
            tensor::checkpoint(stop);
            throw std::runtime_error(e.what());
        }
        tensor::checkpoint(stop);
    }

private:
    Signature signature_;
    Ort::MemoryInfo cpu_ = Ort::MemoryInfo::CreateCpu(OrtArenaAllocator, OrtMemTypeDefault);
    Ort::Session session_;
    std::vector<const char *> names_;
};
} // namespace
#endif

std::optional<Backend> onnx_cpu() {
#ifdef DIDPIX_WITH_ORT
    using D = tensor::DType;
    // Conservative preflight profile. ORT performs operator-specific validation.
    Profile profile{"ONNX Runtime",
                    Ort::GetVersionString(),
                    "cpu",
                    10,
                    {{"", 22}, {"ai.onnx.ml", 5}},
                    {D::boolean, D::u8, D::i8, D::u16, D::i16, D::u32, D::i32, D::u64, D::i64,
                     D::f16, D::bf16, D::f32, D::f64}};
    return Backend(std::move(profile), [](const Graph &graph, const Artifact &artifact,
                                          const Files &files, Options options) {
        try {
            return std::make_unique<Cpu>(graph, artifact, files, options);
        } catch (const Ort::Exception &e) {
            throw std::runtime_error(e.what());
        }
    });
#else
    return {};
#endif
}
} // namespace didpix::model
