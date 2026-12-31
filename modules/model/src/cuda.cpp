#include <didpix/model/cuda.hpp>

namespace didpix::model {
namespace {

/// Collect the same symbolic dimensions and address ranges for both sides.
/// Device addresses are compared as numbers and never dereferenced here.
struct Plan {
    const Signature &signature;
    CudaOptions gpu;
    std::stop_token stop;
    Symbols symbols{};
    std::vector<Interval> ranges{};

    std::vector<DevicePort> ports(std::span<const Resident> bindings, bool writer,
                                  size_t capacity) {
        const auto declared = writer ? signature.outputs() : signature.inputs();
        std::vector<bool> seen(declared.size());
        std::vector<DevicePort> result;
        result.reserve(bindings.size());
        for (const auto &[name, value] : bindings) {
            tensor::checkpoint(stop);
            const auto index = writer ? signature.output(name) : signature.input(name);
            if (seen[index] || value.device() != gpu.device) {
                throw std::invalid_argument("Repeated port or mismatched CUDA device");
            }
            if (writer && !value.writable()) {
                throw std::invalid_argument("Read-only CUDA output");
            }
            seen[index] = true;
            const auto bytes =
                match_bytes(declared[index], value.dtype(), value.layout().shape(), symbols);
            if (bytes > capacity || bytes > gpu.io_bytes) {
                throw std::length_error("CUDA binding budget exceeded");
            }
            capacity -= bytes;
            gpu.io_bytes -= bytes;
            const auto start = reinterpret_cast<uintptr_t>(value.address());
            ranges.push_back({start, start + bytes, writer});
            result.push_back({index, value});
        }
        return result;
    }
};
} // namespace

bool run_device(Session &session, std::span<const Resident> inputs,
                std::span<const Resident> outputs, Limits limits, Phase phase) {
    tensor::checkpoint(limits.stop);
    const auto &gpu = session.identity().cuda;
    const auto &signature = session.signature();
    if (!gpu || inputs.size() != signature.inputs().size() || outputs.empty() ||
        outputs.size() > signature.outputs().size()) {
        throw std::invalid_argument("Expected CUDA worker, all inputs and selected outputs");
    }
    Plan plan{signature, *gpu, limits.stop};
    plan.ranges.reserve(inputs.size() + outputs.size());
    auto reads = plan.ports(inputs, false, limits.inputs);
    auto writes = plan.ports(outputs, true, limits.outputs);
    check_ranges(plan.ranges);
    return session.dispatch_device(reads, writes, phase, limits.stop);
}
} // namespace didpix::model
