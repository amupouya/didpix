#include <didpix/apps/inspector/parity.hpp>
#include <map>
#include <array>
#include <cmath>

namespace didpix::apps::inspector {

namespace {
using Index = std::map<std::string_view, std::array<const tensor::View *, 2>>;

void index(Index &names, std::span<const model::Input> ports, size_t side, size_t &bytes,
           std::stop_token stop) {
    for (auto &p : ports) {
        tensor::checkpoint(stop);
        auto &slot = names[p.name][side];
        if (p.name.empty() || slot) {
            throw std::invalid_argument("Ambiguous capture name");
        }
        auto n = p.value.layout().bytes(p.value.dtype());
        if (n > bytes) {
            throw std::length_error("Capture budget exceeded");
        }
        bytes -= n;
        slot = &p.value;
    }
}

void compare(Parity &out, Stage stage, std::span<const model::Input> actual,
             std::span<const model::Input> ref, tensor::Tolerance tolerance, size_t bytes,
             std::stop_token stop) {
    if (!std::isfinite(tolerance.absolute) || !std::isfinite(tolerance.relative) ||
        tolerance.absolute < 0 || tolerance.relative < 0) {
        throw std::invalid_argument("Invalid parity tolerance");
    }
    Index names;
    index(names, actual, 0, bytes, stop);
    index(names, ref, 1, bytes, stop);
    out.incomplete |= names.empty();
    for (auto &[name, pair] : names) {
        tensor::checkpoint(stop);
        auto [a, b] = pair;
        auto &row = out.rows.emplace_back(Comparison{std::string(name), stage, !a, !b});
        if (!a || !b) {
            out.incomplete = true;
            continue;
        }
        row.shape = a->layout().shape() != b->layout().shape();
        row.dtype = a->dtype() != b->dtype();
        if (!row.shape) {
            row.values = tensor::compare(*a, *b, tolerance, stop);
        }
        if (!out.first && (row.shape || (row.dtype && out.tolerances.require_dtype) ||
                           (row.values && row.values->mismatches))) {
            out.first = stage;
        }
    }
}
} // namespace

Parity parity(Capture a, Capture b, Tolerances policy, model::Limits limits) {
    tensor::checkpoint(limits.stop);
    Parity out{policy, {}, {}, false};
    compare(out, Stage::input, a.inputs, b.inputs, policy.inputs, limits.inputs, limits.stop);
    compare(out, Stage::output, a.outputs, b.outputs, policy.outputs, limits.outputs, limits.stop);
    return out;
}

} // namespace didpix::apps::inspector
