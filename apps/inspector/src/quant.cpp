#include <didpix/apps/inspector/quant.hpp>
#include <didpix/tensor/view.hpp>
#include <algorithm>
#include <cmath>

namespace didpix::apps::inspector {

std::vector<Quant> quant(const model::Report &report, std::stop_token stop) {
    tensor::checkpoint(stop);
    std::vector<Quant> result;
    result.reserve(report.quantization.size());
    for (const auto &q : report.quantization) {
        tensor::checkpoint(stop);
        Quant row{result.size(), QuantState::known, q.scales.empty(),
                  !q.zero.empty() && q.zeros.empty(), q.scales.size() > 1 && !q.axis};
        if (row.scale_missing || row.zero_missing || row.axis_missing) {
            row.state = QuantState::unresolved;
        }
        auto invalid_scale = [](double n) { return !std::isfinite(n) || n <= 0; };
        auto invalid_zero = [](double n) { return !std::isfinite(n) || std::trunc(n) != n; };
        if (q.scale.empty() || (q.zero.empty() && !q.zeros.empty()) ||
            (!q.zeros.empty() && !q.scales.empty() && q.zeros.size() != q.scales.size()) ||
            std::ranges::any_of(q.scales, invalid_scale) ||
            std::ranges::any_of(q.zeros, invalid_zero)) {
            row.state = QuantState::invalid;
        }
        result.push_back(row);
    }
    return result;
}

} // namespace didpix::apps::inspector
