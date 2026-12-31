# Inspect and run a model

[Tutorial](README.md) · [Benchmark reports](../benchmarks/README.md)

Start with [offline inspection](../../modules/model/tests/inspect.cpp). The
`didpix::model.inspect` target reads ONNX metadata and tensor declarations
without loading an execution provider. The example below resolves a symbolic
batch dimension named `N` for storage estimates.

```cpp
#include <didpix/model/inspect.hpp>

namespace dp = didpix;

dp::model::Report inspect_file(const std::filesystem::path &path) {
    dp::model::Artifact file{dp::io::Reader{dp::io::File{path}}};
    dp::model::Graph graph{file};
    return dp::model::inspect(graph, {{"N", 3}});
}
```

| Task | C++ targets |
| --- | --- |
| Describe named inputs, dimensions and external resources | `didpix::model.signature`, `didpix::model.meta` |
| Read the main graph, estimate payload sizes and check conventions | `didpix::model.graph`, `didpix::model.inspect`, `didpix::model.compat` |
| Compile for a selected device and reuse one worker | `didpix::model.backend`, `didpix::model.session` |
| Bind compact views, request raw outputs and split aligned rows | `didpix::model.bind`, `didpix::model.run`, `didpix::model.batch` |
| Allocate GPU buffers and keep intermediate results on the device | `didpix::tensor.cuda`, `didpix::model.cuda` (optional) |

The [CPU example](../../modules/model/tests/run.cpp) uses ONNX Runtime. Provide an
explicit role for each output, such as `raw`, and supply external weights by
name. The loader never downloads weights. Use trusted model files. The reader
defaults to 256 MiB for the model file. Weight counts include dense initializers
and memory estimates cover logical tensor bytes only. The runtime has its own
workspace and may allocate additional memory.

The CPU adapter accepts numeric and Boolean tensors with known rank. Its
preflight profile covers ONNX IR through 10, the default opset through 22 and
`ai.onnx.ml` through 5. The runtime verifies operator support at compilation.
Nested graphs, sparse initializers and local functions are flagged during
inspection and excluded from execution. Supply exact extents for data-dependent
outputs. [Batch execution](../../modules/model/tests/batch.cpp) slices the leading
axis of named inputs and reuses shared tensors. Image preprocessing belongs to
`pipe`. Decoding detections and assigning classes belong to `predict`.

## Optional NVIDIA execution

Select CUDA explicitly when creating a worker. For a graph with embedded
weights and known output roles, the same [host inputs](../../modules/model/tests/run_cuda.cpp)
work with both providers.

```cpp
#include <didpix/model/run.hpp>
#include <stdexcept>

namespace dp = didpix;

dp::model::Session cuda_worker(const dp::model::Graph &graph,
                               const dp::model::Artifact &file,
                               const dp::model::Properties &roles) {
    auto backend = dp::model::onnx_cuda(
        {.device = 0, .arena_bytes = 512u << 20, .io_bytes = 64u << 20});
    if (!backend) {
        throw std::runtime_error("DidPix was built without CUDA");
    }
    return dp::model::Session(*backend, graph, file, roles);
}
```

Reuse the worker across calls to `model::run` or `model::batch`. Selecting an
unavailable device raises an error. By default `onnx_cuda()` rejects graphs that need CPU
operators. To allow partitioning explicitly, use
`onnx_cuda({.device = 0, .allow_cpu = true})`. The session reports
`cuda:0+cpu`. This indicates permission to partition, without guaranteeing
that every operator runs on the GPU. CUDA must still be available.
Use `onnx_cpu()` for CPU-only execution.

- `io_bytes` bounds all inputs and requested outputs together per call.
  [Batch execution](../../modules/model/tests/batch_cuda.cpp) counts shared inputs
  once per call and reduces the row count before dispatch when needed.
- `arena_bytes` limits the [ONNX Runtime device arena](https://onnxruntime.ai/docs/execution-providers/CUDA-ExecutionProvider.html#gpu_mem_limit).
  Allow extra memory for the CUDA context, workspaces and caller buffers.
- To [chain calls on one GPU](../../modules/model/tests/cuda.cpp), allocate buffers
  with `tensor::CudaPool` and pass named inputs and outputs to `model::run_device`.
  Supply exact output shapes. Row views share storage. Intermediate tensors
  can feed the next call without a round trip through host memory.

### External CUDA storage

In a CUDA build, borrow a compact device region once and reuse it across
synchronous calls. Pass a shared owner that keeps the allocation alive and
the stream on which the producer finished writing. The default stream is
selected explicitly with `nullptr`.

```cpp
auto input = didpix::tensor::CudaBuffer::borrow(
    {device, pointer, byte_count, owner}, didpix::tensor::DType::f32,
    {1, 3, 224, 224}, producer_stream);
```

The borrow waits for that stream once. Keep other writers off the region
until the last borrow or row view is gone. Inputs are read-only by default.
Set the last field of `ExternalCuda` to `true` for a writable output. The
owner remains responsible for allocation and release. A borrow does not
consume the DidPix pool budget. The driver must recognize the device
allocation and its range. Host, managed and unsupported memory are rejected.
See the [device tests](../../modules/tensor/tests/cuda.cpp) for bounds and
[resident inference](../../modules/model/tests/cuda.cpp) for output binding.
