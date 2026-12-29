#include <didpix/apps/converter/plan.hpp>

namespace didpix::apps::converter {
namespace {

std::vector<fmt::Finding> decisions(const Request &expected, std::optional<Approval> approval) {
    if (!approval) {
        return {};
    }
    if (approval->request != expected) {
        throw std::invalid_argument("Stale conversion approval");
    }
    return std::move(approval->fields);
}

} // namespace

Plan::Plan(Detection detection, std::optional<Approval> approval, bool complete, size_t examples,
           data::Limits limits)
    : detection_(std::move(detection)),
      decisions_(decisions(detection_.identity().request, std::move(approval))),
      checked_(fmt::check(detection_.identity().request.key, detection_.findings(), decisions_,
                          complete, examples, limits)) {}

void Plan::require(const Request &current) const {
    const auto &expected = detection_.identity().request;
    if (current.image != expected.image || current.path != expected.path) {
        throw std::invalid_argument("Changed sample or label destination");
    }
    checked_.require(current.key);
}
} // namespace didpix::apps::converter
