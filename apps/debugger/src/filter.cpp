#include <didpix/apps/debugger/filter.hpp>

namespace didpix::apps::debugger {

Diagnosis diagnose(const Observation &observed, const ann::Measurement &m,
                   ann::SchemaVersion schema, const ann::Policy &policy) {
    auto &r = observed.record;
    if (m.object != r.object.id || (r.visibility && m.visibility && m.visibility != r.visibility)) {
        throw std::invalid_argument("Conflicting object evidence");
    }
    if (observed.uncertain || r.policy != policy.version() || schema != policy.schema() ||
        r.change == pipe::Change::unknown) {
        return {Finding::unknown, {}};
    }
    auto measured = m;
    if (r.visibility) {
        measured.visibility = r.visibility;
    }
    auto expected = policy.decide(measured);
    if (expected.reason == ann::Reason::missing) {
        return {Finding::unknown, expected};
    }
    auto actual = ann::Action::keep;
    switch (r.change) {
    case pipe::Change::dropped:
        actual = ann::Action::drop;
        break;
    case pipe::Change::ignored:
        actual = ann::Action::ignore;
        break;
    case pipe::Change::review:
        actual = ann::Action::review;
        break;
    default:
        break;
    }
    return {expected.action == actual ? Finding::expected : Finding::suspect, expected};
}

std::vector<pipe::Verdict> reconsider(std::span<const pipe::Derived> rows,
                                      ann::SchemaVersion schema, const ann::Policy &policy,
                                      pipe::LabelLimits limits) {
    return pipe::evaluate(rows, schema, policy, limits);
}

} // namespace didpix::apps::debugger
