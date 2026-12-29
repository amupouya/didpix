#include <didpix/tensor/device.hpp>
#include <didpix/tensor/copy.hpp>
#include <didpix/buf/batch.hpp>
#include <didpix/buf/size.hpp>
#include <algorithm>

namespace didpix::tensor {

namespace {

// A device region is an opaque allocation. Check access and byte bounds before handing it to
// the transfer implementation.
std::size_t validate(const DeviceView &v, bool writing) {
    const auto &r = v.region;
    if (!r.kind || !r.allocation || (writing && v.read_only)) {
        throw std::invalid_argument("Invalid device allocation or access");
    }
    if (v.shape.size() > max_rank) {
        throw std::length_error("Device rank exceeds limit");
    }
    const auto item = width(v.dtype);
    const auto size = buf::mul(buf::elements(v.shape), item);
    if (r.offset > v.capacity || size > v.capacity - r.offset) {
        throw std::length_error("Device range exceeds allocation");
    }
    if (size && r.offset % item) {
        throw std::invalid_argument("Unaligned device offset");
    }
    return size;
}

void match(const DeviceView &v, DType type, const Shape &shape) {
    if (v.dtype != type || v.shape != shape) {
        throw std::invalid_argument("Transfer dtype or shape mismatch");
    }
}

template <class Endpoint>
Endpoint chunk(Endpoint endpoint, std::size_t offset, std::size_t n) {
    if (auto *r = std::get_if<Region>(&endpoint)) {
        r->offset += offset;
    } else {
        endpoint = std::get<0>(endpoint).subspan(offset, n);
    }
    return endpoint;
}

Transfer send(Source src, Target dst, std::size_t bytes, DType type, const Backend &backend,
              std::size_t cap, const std::stop_token &stop) {
    checkpoint(stop);
    if (!bytes) {
        return {};
    }
    if (!backend) {
        throw std::invalid_argument("Missing device backend");
    }
    const auto item = width(type);
    const auto block = buf::batch_size(bytes / item, {bytes / item, cap}, item) * item;
    Transfer done{};
    while (done.bytes < bytes) {
        const auto n = std::min(bytes - done.bytes, block);
        backend(chunk(src, done.bytes, n), chunk(dst, done.bytes, n), n);
        done.bytes += n;
        ++done.calls;
        checkpoint(stop);
    }
    return done;
}

} // namespace

Transfer transfer(const View &source, const Writable &dest, const std::stop_token &stop) {
    const auto bytes = source.layout().bytes(source.dtype());
    copy(source, dest, stop);
    return {bytes, 0};
}

Transfer transfer(const View &source, const DeviceView &dest, const Backend &backend,
                  std::size_t cap, const std::stop_token &stop) {
    match(dest, source.dtype(), source.layout().shape());
    return send(source.flat(), dest.region, validate(dest, true), dest.dtype, backend, cap, stop);
}

Transfer transfer(const DeviceView &source, const Writable &dest, const Backend &backend,
                  std::size_t cap, const std::stop_token &stop) {
    match(source, dest.dtype(), dest.layout().shape());
    return send(source.region, dest.flat(), validate(source, false), source.dtype, backend, cap,
                stop);
}

Transfer transfer(const DeviceView &source, const DeviceView &dest, const Backend &backend,
                  std::size_t cap, const std::stop_token &stop) {
    match(dest, source.dtype, source.shape);
    const auto n = validate(source, false);
    validate(dest, true);
    const auto &a = source.region, &b = dest.region;
    if (a.kind == b.kind && a.index == b.index && a.allocation == b.allocation &&
        a.offset < b.offset + n && b.offset < a.offset + n) {
        throw std::invalid_argument("Overlapping device ranges");
    }
    return send(a, b, n, source.dtype, backend, cap, stop);
}

} // namespace didpix::tensor
