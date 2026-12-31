#include <didpix/tensor/cuda.hpp>
#include <didpix/tensor/slice.hpp>
#include <cuda_runtime_api.h>
#include <cudaTypedefs.h>
#include <atomic>
#include <stdexcept>

namespace didpix::tensor {
namespace {

void check(cudaError_t error) {
    if (error != cudaSuccess) {
        throw std::runtime_error(std::string("CUDA: ") + cudaGetErrorString(error));
    }
}

// A worker may be borrowed from a host thread that already uses another GPU.
class Current {
public:
    explicit Current(int device) {
        check(cudaGetDevice(&previous_));
        changed_ = device != previous_;
        if (changed_) {
            check(cudaSetDevice(device));
        }
    }

    ~Current() {
        if (changed_) {
            (void)cudaSetDevice(previous_);
        }
    }

private:
    int previous_ = 0;
    bool changed_ = false;
};

void *address(Region r) {
    return reinterpret_cast<void *>(static_cast<uintptr_t>(r.allocation) + r.offset);
}

// tensor::transfer has already validated both ranges and cut them into
// element-aligned chunks. Both endpoints remain pinned throughout the transfer.
void move_bytes(Source source, Target target, size_t bytes) {
    if (const auto *host = std::get_if<0>(&source)) {
        check(cudaMemcpy(address(std::get<Region>(target)), host->data(), bytes,
                         cudaMemcpyHostToDevice));
    } else if (const auto *dest = std::get_if<0>(&target)) {
        check(cudaMemcpy(dest->data(), address(std::get<Region>(source)), bytes,
                         cudaMemcpyDeviceToHost));
    } else {
        check(cudaMemcpy(address(std::get<Region>(target)), address(std::get<Region>(source)),
                         bytes, cudaMemcpyDeviceToDevice));
    }
}
} // namespace

std::vector<CudaDevice> cuda_devices() {
    int count = 0;
    auto status = cudaGetDeviceCount(&count);
    if (status == cudaErrorNoDevice || status == cudaErrorInsufficientDriver) {
        return {};
    }
    check(status);
    std::vector<CudaDevice> devices;
    for (int i = 0; i < count; ++i) {
        cudaDeviceProp info{};
        check(cudaGetDeviceProperties(&info, i));
        devices.push_back({i, info.name, info.major, info.minor, info.totalGlobalMem});
    }
    return devices;
}

struct CudaPool::Budget {
    int device;
    size_t limit;
    std::atomic_size_t used{0};

    void reserve(size_t bytes) {
        auto live = used.load();
        do {
            if (bytes > limit - live) {
                throw std::length_error("CUDA allocation budget exceeded");
            }
        } while (!used.compare_exchange_weak(live, live + bytes));
    }
};

struct CudaBuffer::Storage {
    std::shared_ptr<CudaPool::Budget> budget;
    size_t bytes;
    void *pointer = nullptr;
    int device;
    std::shared_ptr<const void> owner;
    bool writable = true;

    explicit Storage(ExternalCuda region)
        : bytes(region.bytes), pointer(region.address), device(region.device),
          owner(std::move(region.owner)), writable(region.writable) {}

    Storage(std::shared_ptr<CudaPool::Budget> pool, size_t size)
        : budget(std::move(pool)), bytes(size), device(budget->device) {
        if (!bytes) {
            return;
        }
        Current current(budget->device);
        budget->reserve(bytes);
        auto status = cudaMalloc(&pointer, bytes);
        if (status != cudaSuccess) {
            budget->used -= bytes;
            check(status);
        }
    }

    ~Storage() {
        if (pointer && budget) {
            // cudaFree accepts the allocation address regardless of the
            // calling thread's current device. Destruction must not throw.
            (void)cudaFree(pointer);
            budget->used -= bytes;
        }
    }
};

CudaPool::CudaPool(int device, size_t bytes) : budget_(std::make_shared<Budget>()) {
    int count = 0;
    check(cudaGetDeviceCount(&count));
    if (device < 0 || device >= count) {
        throw std::out_of_range("Unknown CUDA device");
    }
    budget_->device = device;
    budget_->limit = bytes;
}

size_t CudaPool::used() const noexcept {
    return budget_->used.load();
}

size_t CudaPool::limit() const noexcept {
    return budget_->limit;
}

int CudaPool::device() const noexcept {
    return budget_->device;
}

CudaBuffer CudaPool::allocate(DType type, Shape shape) const {
    Layout layout(std::move(shape));
    auto storage = std::make_shared<CudaBuffer::Storage>(budget_, layout.bytes(type));
    return CudaBuffer(std::move(storage), type, std::move(layout));
}

CudaBuffer::CudaBuffer(std::shared_ptr<Storage> storage, DType type, Layout layout)
    : storage_(std::move(storage)), type_(type), layout_(std::move(layout)) {}

namespace {

// Resolve through cudart so CPU builds and runtime-only CUDA installations
// do not need a driver library at link time.
PFN_cuMemGetAddressRange allocation_query() {
    void *entry = nullptr;
#if CUDART_VERSION >= 12050
    check(
        cudaGetDriverEntryPointByVersion("cuMemGetAddressRange", &entry, 3020, cudaEnableDefault));
#else
    check(cudaGetDriverEntryPoint("cuMemGetAddressRange", &entry, cudaEnableDefault));
#endif
    if (!entry) {
        throw std::runtime_error("CUDA allocation query unavailable");
    }
    return reinterpret_cast<PFN_cuMemGetAddressRange>(entry);
}

} // namespace

CudaBuffer CudaBuffer::borrow(ExternalCuda region, DType type, Shape shape, void *producer_stream) {
    Layout layout(std::move(shape));
    const auto size = layout.bytes(type);
    const auto start = reinterpret_cast<uintptr_t>(region.address);
    if (!region.owner || !start || !size || start % width(type) || region.device < 0) {
        throw std::invalid_argument("Expected a pinned, aligned CUDA region");
    }
    if (size > region.bytes) {
        throw std::length_error("CUDA tensor exceeds supplied region");
    }
    cudaPointerAttributes attributes{};
    check(cudaPointerGetAttributes(&attributes, region.address));
    if (attributes.type != cudaMemoryTypeDevice || attributes.device != region.device) {
        throw std::invalid_argument("Expected device memory on the declared GPU");
    }
    Current current(region.device);
    static const auto query = allocation_query();
    CUdeviceptr base = 0;
    size_t capacity = 0;
    if (query(&base, &capacity, start) != CUDA_SUCCESS || start < base || start - base > capacity ||
        region.bytes > capacity - (start - base)) {
        throw std::invalid_argument("Invalid or unsupported CUDA allocation range");
    }
    check(cudaStreamSynchronize(static_cast<cudaStream_t>(producer_stream)));
    return CudaBuffer(std::make_shared<Storage>(std::move(region)), type, std::move(layout));
}

bool CudaBuffer::writable() const noexcept {
    return storage_->writable;
}

int CudaBuffer::device() const noexcept {
    return storage_->device;
}

size_t CudaBuffer::bytes() const {
    return layout_.bytes(type_);
}

void *CudaBuffer::address() const & noexcept {
    const auto base = reinterpret_cast<uintptr_t>(storage_->pointer);
    return reinterpret_cast<void *>(base + layout_.origin() * width(type_));
}

DeviceView CudaBuffer::view(bool read_only) const {
    // Empty buffers also need a nonzero identity, but never reach cudaMemcpy.
    const auto id =
        reinterpret_cast<uintptr_t>(storage_->pointer ? storage_->pointer : storage_.get());
    return {{1, static_cast<uint32_t>(device()), id, layout_.origin() * width(type_)},
            storage_->bytes,
            type_,
            layout_.shape(),
            read_only || !writable()};
}

CudaBuffer CudaBuffer::rows(size_t first, size_t count) const {
    if (!layout_.rank() || first > layout_.shape()[0] || count > layout_.shape()[0] - first ||
        first + count > PTRDIFF_MAX) {
        throw std::out_of_range("Invalid CUDA row window");
    }
    return CudaBuffer(
        storage_, type_,
        slice(layout_, 0, {static_cast<ptrdiff_t>(first), static_cast<ptrdiff_t>(first + count)}));
}

Transfer CudaBuffer::upload(const View &source, size_t chunk, std::stop_token stop) const {
    Current current(device());
    auto result = transfer(source, view(false), move_bytes, chunk, stop);
    if (result.bytes) {
        check(cudaStreamSynchronize(nullptr));
    }
    return result;
}

Transfer CudaBuffer::download(const Writable &dest, size_t chunk, std::stop_token stop) const {
    Current current(device());
    return transfer(view(true), dest, move_bytes, chunk, stop);
}

Transfer CudaBuffer::copy_to(const CudaBuffer &dest, size_t chunk, std::stop_token stop) const {
    if (device() != dest.device()) {
        throw std::invalid_argument("Cross-device copy requires an explicit route");
    }
    // Two external subregions of one slab can have distinct base pointers.
    const auto a = reinterpret_cast<uintptr_t>(address());
    const auto b = reinterpret_cast<uintptr_t>(dest.address());
    if (bytes() && dest.bytes() && (a <= b ? b - a < bytes() : a - b < dest.bytes())) {
        throw std::invalid_argument("Overlapping CUDA regions");
    }
    Current current(device());
    auto result = transfer(view(true), dest.view(false), move_bytes, chunk, stop);
    if (result.bytes) {
        check(cudaStreamSynchronize(nullptr));
    }
    return result;
}
} // namespace didpix::tensor
