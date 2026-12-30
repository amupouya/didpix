#include <didpix/apps/probe/capture.hpp>

namespace didpix::apps::probe {

namespace {
void require_input(Site site) {
    if (site != Site::input) {
        throw std::invalid_argument("Pre-inference capture required");
    }
}
} // namespace

void validate(Capture c) {
    require_input(c.site);
    if (!c.values.layout().size() || c.values.dtype() == tensor::DType::boolean) {
        throw std::invalid_argument("Expected nonempty numeric samples");
    }
}

Facts inspect(Capture c, std::stop_token stop) {
    validate(c);
    return {c.values.layout().shape(), c.values.dtype(), tensor::stats(c.values, stop)};
}

tensor::Tensor load(std::span<const std::byte> bytes, Site site, const media::Limits &limits) {
    require_input(site);
    auto result = media::npy(io::Reader(bytes), limits);
    validate({result.read(), site});
    return result;
}

tensor::Tensor decode(Capture c, tensor::Quant params, size_t limit, std::stop_token stop) {
    validate(c);
    tensor::checkpoint(stop);
    tensor::Tensor real(tensor::DType::f32, c.values.layout().shape(), limit);
    tensor::dequantize(c.values, real.write(), params, stop);
    return real;
}

} // namespace didpix::apps::probe
