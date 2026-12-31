#include <didpix/apps/benchmark/check.hpp>
#include <cmath>
#include <stdexcept>

namespace didpix::apps::benchmark {
void validate(const Check &c) {
    if (c.proof == Proof::unknown && c == Check{}) {
        return;
    }
    if (c.reference.empty() || c.absolute < 0 || c.relative < 0 || !std::isfinite(c.absolute) ||
        !std::isfinite(c.relative)) {
        throw std::invalid_argument("Invalid reference or tolerances");
    }
    if (c.proof == Proof::parity && !c.score && c.metric.empty() && c.mismatches <= c.elements &&
        c.samples <= c.elements && (c.samples || !c.elements)) {
        return;
    }
    if (c.proof == Proof::evaluation && c.score && std::isfinite(*c.score) && !c.metric.empty() &&
        c.samples && !c.mismatches && !c.elements && !c.absolute && !c.relative && !c.equal_nan) {
        return;
    }
    throw std::invalid_argument("Invalid output evidence");
}

Check parity(std::string reference, tensor::Tolerance t) {
    Check c;
    c.proof = Proof::parity;
    c.reference = std::move(reference);
    c.absolute = t.absolute;
    c.relative = t.relative;
    c.equal_nan = t.equal_nan;
    validate(c);
    return c;
}

void check(Check &c, const Sample &a, const Sample &b, const tensor::View &v,
           const tensor::View &r) {
    if (a != b || !a.id || !a.revision || c.proof != Proof::parity) {
        throw std::invalid_argument("Unpaired output");
    }
    validate(c);
    auto diff = tensor::compare(v, r, {c.absolute, c.relative, c.equal_nan});
    if (!diff.count || diff.count > UINT64_MAX - c.elements) {
        throw std::invalid_argument("Invalid output size");
    }
    c.elements += diff.count;
    c.mismatches += diff.mismatches;
    ++c.samples;
}

Check evaluation(std::string reference, std::string metric, uint64_t samples, double score) {
    Check c;
    c.proof = Proof::evaluation;
    c.reference = std::move(reference);
    c.metric = std::move(metric);
    c.samples = samples;
    c.score = score;
    validate(c);
    return c;
}
} // namespace didpix::apps::benchmark
