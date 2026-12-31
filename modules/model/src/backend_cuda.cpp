#include "backend_ort.hpp"
#include <didpix/tensor/cuda.hpp>
#include <algorithm>

namespace didpix::model {

std::optional<Backend> onnx_cuda(CudaOptions options) {
    if (!options.arena_bytes || !options.io_bytes) {
        throw std::invalid_argument("CUDA budgets must be positive");
    }
    if (options.device < 0 ||
        static_cast<size_t>(options.device) >= tensor::cuda_devices().size()) {
        throw std::out_of_range("Unknown CUDA device");
    }
    const auto providers = Ort::GetAvailableProviders();
    if (std::ranges::find(providers, "CUDAExecutionProvider") == providers.end()) {
        throw std::runtime_error("ONNX Runtime lacks a CUDA provider");
    }
    return ort::backend(options);
}

namespace ort {
void enable(Ort::SessionOptions &config, CudaOptions options) {
    OrtCUDAProviderOptions provider{};
    provider.device_id = options.device;
    provider.gpu_mem_limit = options.arena_bytes;
    provider.arena_extend_strategy = 1; // Grow by the requested size.
    provider.cudnn_conv_algo_search = OrtCudnnConvAlgoSearchHeuristic;
    provider.do_copy_in_default_stream = 1;
    if (!options.allow_cpu) {
        config.AddConfigEntry("session.disable_cpu_ep_fallback", "1");
    }
    config.AppendExecutionProvider_CUDA(provider);
}

void bind(Ort::IoBinding &binding, const Signature &signature, CudaOptions options,
          std::span<const DevicePort> inputs, std::span<const DevicePort> outputs) {
    Ort::MemoryInfo memory("Cuda", OrtDeviceAllocator, options.device, OrtMemTypeDefault);
    auto attach = [&](const DevicePort &entry, bool writer) {
        const auto ports = writer ? signature.outputs() : signature.inputs();
        const auto &buffer = entry.value;
        if (entry.index >= ports.size() || buffer.device() != options.device) {
            throw std::invalid_argument("Wrong CUDA device or port");
        }
        if (writer && !buffer.writable()) {
            throw std::invalid_argument("Read-only CUDA output");
        }
        if (buffer.bytes() > options.io_bytes) {
            throw std::length_error("CUDA I/O budget exceeded");
        }
        options.io_bytes -= buffer.bytes();
        const auto &port = ports[entry.index];
        auto value = wrap(memory, port, buffer.dtype(), buffer.layout().shape(), buffer.address(),
                          buffer.bytes());
        if (writer) {
            binding.BindOutput(port.name.c_str(), value);
        } else {
            binding.BindInput(port.name.c_str(), value);
        }
    };
    for (const auto &input : inputs) {
        attach(input, false);
    }
    for (const auto &output : outputs) {
        attach(output, true);
    }
}
} // namespace ort
} // namespace didpix::model
