#pragma once

/// @file
/// @brief Explicit, bounded CUDA storage and synchronous tensor transfers.

#include <didpix/tensor/device.hpp>
#include <memory>
#include <string>

namespace didpix::tensor {

struct CudaDevice {
    int index;
    std::string name;
    int major, minor;
    std::size_t total;
};

/// Return visible devices in CUDA ordinal order. An unavailable driver
/// yields an empty inventory. Other runtime errors propagate.
[[nodiscard]] std::vector<CudaDevice> cuda_devices();

class CudaBuffer;

/// Copies share a live-byte budget on one device. Each allocation is released
/// after its last view, even if the pool has gone out of scope.
class CudaPool {
public:
    CudaPool(int device, std::size_t bytes);
    [[nodiscard]] std::size_t used() const noexcept;
    [[nodiscard]] std::size_t limit() const noexcept;
    [[nodiscard]] int device() const noexcept;
    [[nodiscard]] CudaBuffer allocate(DType type, Shape shape) const;

private:
    friend class CudaBuffer;
    struct Budget;
    std::shared_ptr<Budget> budget_;
};

/// A contiguous region from the CUDA device allocator. The owner pins the
/// producer allocation and its deleter. The region may begin inside a slab.
struct ExternalCuda {
    int device;
    void *address;
    std::size_t bytes;
    std::shared_ptr<const void> owner;
    bool writable = false;
};

/// A compact device tensor. Copies and row windows share storage. Data is
/// uninitialized until explicitly written. Device addresses are not host spans.
class CudaBuffer {
public:
    /// Validate the device allocation and wait once on the producer's cudaStream_t
    /// (nullptr selects its default stream). The producer must defer conflicting
    /// access until the last borrow is released. No copies or pool charges.
    [[nodiscard]] static CudaBuffer borrow(ExternalCuda region, DType type, Shape shape,
                                           void *producer_stream);

    [[nodiscard]] bool writable() const noexcept;

    [[nodiscard]] int device() const noexcept;

    [[nodiscard]] DType dtype() const noexcept { return type_; }

    [[nodiscard]] const Layout &layout() const & noexcept { return layout_; }

    const Layout &layout() const && = delete;
    [[nodiscard]] std::size_t bytes() const;
    [[nodiscard]] void *address() const & noexcept;
    void *address() const && = delete;

    /// Select contiguous rows on axis zero, retaining the allocation.
    [[nodiscard]] CudaBuffer rows(std::size_t first, std::size_t count) const;

    /// Limit individual transfer requests in bytes. Cancellation and transfer
    /// errors invalidate the destination until a complete subsequent write.
    [[nodiscard]] Transfer upload(const View &source, std::size_t chunk = 1u << 24,
                                  std::stop_token stop = {}) const;
    [[nodiscard]] Transfer download(const Writable &dest, std::size_t chunk = 1u << 24,
                                    std::stop_token stop = {}) const;
    [[nodiscard]] Transfer copy_to(const CudaBuffer &dest, std::size_t chunk = 1u << 24,
                                   std::stop_token stop = {}) const;

private:
    friend class CudaPool;
    struct Storage;
    CudaBuffer(std::shared_ptr<Storage> storage, DType type, Layout layout);
    [[nodiscard]] DeviceView view(bool read_only) const;
    std::shared_ptr<Storage> storage_;
    DType type_;
    Layout layout_;
};
} // namespace didpix::tensor
