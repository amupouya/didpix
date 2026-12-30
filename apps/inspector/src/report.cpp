#include <didpix/apps/inspector/report.hpp>
#include <sstream>

namespace didpix::apps::inspector {

Report inspect(const Artifact &a, const Request &r, const model::Files &resources) {
    auto &info = a.info();
    auto &sig = info.signature;
    auto shape = ports(sig, r.symbols, r.stop);
    auto observed = model::inspect(a.graph(), shape.resolved, r.stop);
    auto storage = memory(observed, r.storage);
    auto coefficients = quant(observed, r.stop);
    return {a.digest(),
            a.bytes(),
            std::move(shape),
            std::move(observed),
            files(a, resources, r.stop),
            storage,
            std::move(coefficients),
            adapter(sig, r.contract.outputs, r.stop),
            spatial(sig, r.contract.spatial, r.contract.supplied, r.stop),
            info.limitations.size()};
}

std::string summary(const Report &r, bool identify, size_t limit) {
    size_t unresolved = 0, invalid = 0;
    for (const auto &record : r.coefficients) {
        unresolved += record.state == QuantState::unresolved;
        invalid += record.state == QuantState::invalid;
    }
    std::ostringstream s;
    s.imbue(std::locale::classic());
    s << std::boolalpha << "{\"offline\":true";
    if (identify) {
        if (r.digest.size() != 64 ||
            r.digest.find_first_not_of("0123456789abcdef") != std::string::npos) {
            throw std::invalid_argument("Invalid model digest");
        }
        s << ",\"digest\":\"" << r.digest << "\"";
    }
    s << ",\"bytes\":" << r.bytes << ",\"inputs\":" << r.interface.inputs.size()
      << ",\"outputs\":" << r.interface.outputs.size()
      << ",\"unresolved_ports\":" << r.measurements.unresolved.size()
      << ",\"operator_kinds\":" << r.measurements.operators.size()
      << ",\"limitations\":" << r.limitations
      << ",\"external_files\":" << r.inventory.resources.size()
      << ",\"files_complete\":" << r.inventory.complete()
      << ",\"mapping_issues\":" << r.mapping.issues.size()
      << ",\"spatial_issues\":" << r.spatial.issues.size()
      << ",\"quantization_records\":" << r.coefficients.size()
      << ",\"unresolved_quantization\":" << unresolved << ",\"invalid_quantization\":" << invalid
      << ",\"initializer_elements\":" << r.storage.initializer_elements
      << ",\"workers\":" << r.storage.assumptions.workers
      << ",\"shared_weights\":" << r.storage.assumptions.shared_weights
      << ",\"known_bytes\":" << r.storage.known_bytes << ",\"logical_bytes\":";
    if (r.storage.total) {
        s << *r.storage.total;
    } else {
        s << "null";
    }
    s << '}';
    if (s.view().size() > limit) {
        throw std::length_error("Inspector report size");
    }
    return std::move(s).str();
}

} // namespace didpix::apps::inspector
