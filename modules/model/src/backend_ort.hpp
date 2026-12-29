#pragma once
#ifdef DIDPIX_WITH_ORT
#include <didpix/model/backend.hpp>
#include <onnxruntime_cxx_api.h>

namespace didpix::model::ort {
Backend backend(std::optional<CudaOptions> gpu);

/// ORT borrows this storage. The caller owns it through synchronization.
Ort::Value wrap(const Ort::MemoryInfo &memory, const Port &port, tensor::DType type,
                const tensor::Shape &shape, void *data, size_t bytes);

#ifdef DIDPIX_WITH_CUDA
void enable(Ort::SessionOptions &config, CudaOptions options);
void bind(Ort::IoBinding &binding, const Signature &signature, CudaOptions options,
          std::span<const DevicePort> inputs, std::span<const DevicePort> outputs);
#endif
} // namespace didpix::model::ort
#endif
